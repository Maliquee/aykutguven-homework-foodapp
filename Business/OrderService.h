#ifndef PDKPROJECT_ORDERSERVICE_H
#define PDKPROJECT_ORDERSERVICE_H

#include <memory>
#include <vector>
#include "Cart.h"
#include "OrderRepository.h"
#include "Payment.h"
#include "ShopRepository.h"

// Sipariş verme ve sipariş durumu işlemleri
class OrderService {
private:
    OrderRepository& orderRepository;
    ShopRepository& shopRepository;

    Order& getShopOrderOrThrow(int shopId, int orderId);

public:
    OrderService(OrderRepository& orderRepository, ShopRepository& shopRepository);

    // payment: CashOnDelivery, CreditCard veya DebitCard olabilir (ÇOK BİÇİMLİLİK)
    int placeOrder(int customerId, Cart& cart, std::unique_ptr<Payment> payment);

    std::vector<const Order*> getCustomerOrders(int customerId) const;
    std::vector<const Order*> getShopOrders(int shopId) const;
    std::vector<const Order*> getAdvanceableOrders(int shopId) const;
    std::vector<const Order*> getCancellableOrders(int shopId) const;
    const Order& getShopOrder(int shopId, int orderId);   // bulunamazsa hata fırlatır

    // Menü sipariş numarasını sorarken kullanır: geçersizse hata fırlatır
    void ensureCanAdvance(int shopId, int orderId);
    void ensureCanCancel(int shopId, int orderId);

    void advanceOrderStatus(int shopId, int orderId);
    void cancelOrder(int shopId, int orderId);
    void cancelActiveOrders(int shopId);   // mağaza silinirken: Received / Preparing siparişler
};

#endif //PDKPROJECT_ORDERSERVICE_H
