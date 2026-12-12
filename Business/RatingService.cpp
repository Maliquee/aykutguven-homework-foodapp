#include "RatingService.h"
#include <stdexcept>
using namespace std;

RatingService::RatingService(OrderRepository& orderRepository, ShopRepository& shopRepository)
    : orderRepository(orderRepository), shopRepository(shopRepository) {}

Order& RatingService::getRateableOrder(int customerId, int orderId) {
    Order* order = orderRepository.findById(orderId);
    // Başkasının siparişi de "bulunamadı" sayılır
    if (order == nullptr || order->getCustomerId() != customerId)
        throw runtime_error("Order not found");

    order->checkCanRate();   // teslim edilmemiş / zaten puanlanmışsa hata fırlatır

    if (shopRepository.findById(order->getShopId()) == nullptr)
        throw runtime_error("Shop no longer exists");
    return *order;
}

vector<const Order*> RatingService::getRateableOrders(int customerId) {
    vector<const Order*> result;
    for (const Order& order : orderRepository.getAll()) {
        if (order.getCustomerId() == customerId && order.isDelivered() && !order.isRated()
            && shopRepository.findById(order.getShopId()) != nullptr)
            result.push_back(&order);
    }
    return result;
}

void RatingService::ensureCanRate(int customerId, int orderId) {
    getRateableOrder(customerId, orderId);
}

void RatingService::rateOrder(int customerId, int orderId, int score) {
    if (score < 1 || score > 5)
        throw invalid_argument("Rating must be between 1 and 5");

    Order& order = getRateableOrder(customerId, orderId);
    Shop* shop = shopRepository.findById(order.getShopId());

    order.markAsRated();
    shop->addRating(score);

    orderRepository.saveToFile();
    shopRepository.saveToFile();
}
