#include "OrderService.h"
#include <stdexcept>
#include <utility>
using namespace std;

OrderService::OrderService(OrderRepository& orderRepository, ShopRepository& shopRepository)
    : orderRepository(orderRepository), shopRepository(shopRepository) {}

int OrderService::placeOrder(int customerId, Cart& cart, unique_ptr<Payment> payment) {
    if (cart.isEmpty())
        throw runtime_error("Cannot place an order with an empty cart");
    if (!payment)
        throw invalid_argument("Payment method is required");

    Shop* shop = shopRepository.findById(cart.getShopId());
    if (shop == nullptr)
        throw runtime_error("Shop no longer exists");

    // 1) Stok tekrar kontrol edilir (sepete eklendikten sonra değişmiş olabilir)
    for (const CartItem& item : cart.getItems()) {
        Product* product = shop->findProduct(item.getProductId());
        if (product == nullptr)
            throw runtime_error(item.getProductName() + " is no longer available");
        if (!product->isInStock(item.getQuantity()))
            throw runtime_error("Not enough stock for " + item.getProductName());
    }

    // 2) Ödeme: hangi pay() çalışacağı nesnenin gerçek türüne göre belirlenir (ÇOK BİÇİMLİLİK)
    if (!payment->pay())
        throw runtime_error("Payment failed. Please check your card information");

    // 3) Stok düşülür ve sipariş kaydedilir
    for (const CartItem& item : cart.getItems())
        shop->findProduct(item.getProductId())->decreaseStock(item.getQuantity());

    Order order(customerId, shop->getId(), cart.getItems(), std::move(payment));
    int orderId = order.getId();
    orderRepository.add(std::move(order));

    orderRepository.saveToFile();
    shopRepository.saveToFile();
    cart.clear();
    return orderId;
}

vector<const Order*> OrderService::getCustomerOrders(int customerId) const {
    vector<const Order*> result;
    for (const Order& order : orderRepository.getAll()) {
        if (order.getCustomerId() == customerId)
            result.push_back(&order);
    }
    return result;
}

vector<const Order*> OrderService::getShopOrders(int shopId) const {
    vector<const Order*> result;
    for (const Order& order : orderRepository.getAll()) {
        if (order.getShopId() == shopId)
            result.push_back(&order);
    }
    return result;
}

vector<const Order*> OrderService::getAdvanceableOrders(int shopId) const {
    vector<const Order*> result;
    for (const Order& order : orderRepository.getAll()) {
        if (order.getShopId() == shopId && order.canAdvance())
            result.push_back(&order);
    }
    return result;
}

vector<const Order*> OrderService::getCancellableOrders(int shopId) const {
    vector<const Order*> result;
    for (const Order& order : orderRepository.getAll()) {
        if (order.getShopId() == shopId && order.canBeCancelled())
            result.push_back(&order);
    }
    return result;
}

const Order& OrderService::getShopOrder(int shopId, int orderId) {
    return getShopOrderOrThrow(shopId, orderId);
}

// Mağaza sahibi yalnızca kendi mağazasının siparişini değiştirebilir
Order& OrderService::getShopOrderOrThrow(int shopId, int orderId) {
    Order* order = orderRepository.findById(orderId);
    if (order == nullptr || order->getShopId() != shopId)
        throw runtime_error("Order not found");
    return *order;
}

void OrderService::ensureCanAdvance(int shopId, int orderId) {
    getShopOrderOrThrow(shopId, orderId).checkCanAdvance();
}

void OrderService::ensureCanCancel(int shopId, int orderId) {
    getShopOrderOrThrow(shopId, orderId).checkCanCancel();
}

void OrderService::advanceOrderStatus(int shopId, int orderId) {
    Order& order = getShopOrderOrThrow(shopId, orderId);
    order.advanceStatus();
    orderRepository.saveToFile();
}

void OrderService::cancelOrder(int shopId, int orderId) {
    Order& order = getShopOrderOrThrow(shopId, orderId);
    order.cancel();

    // İptal edilen siparişin stokları geri eklenir (ürün silinmediyse)
    Shop* shop = shopRepository.findById(shopId);
    if (shop != nullptr) {
        for (const CartItem& item : order.getItems()) {
            Product* product = shop->findProduct(item.getProductId());
            if (product != nullptr)
                product->increaseStock(item.getQuantity());
        }
        shopRepository.saveToFile();
    }
    orderRepository.saveToFile();
}

void OrderService::cancelActiveOrders(int shopId) {
    // Mağaza silineceği için stok geri eklenmez; yalnızca siparişler iptal edilir
    for (Order& order : orderRepository.getAll()) {
        if (order.getShopId() == shopId && order.canBeCancelled())
            order.cancel();
    }
    orderRepository.saveToFile();
}
