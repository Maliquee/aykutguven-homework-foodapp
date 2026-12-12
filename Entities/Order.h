#ifndef PDKPROJECT_ORDER_H
#define PDKPROJECT_ORDER_H

#include <memory>
#include <vector>
#include "CartItem.h"
#include "OrderStatus.h"
#include "Payment.h"

// KAPSÜLLEME: Durum (status) dışarıdan doğrudan değiştirilemez;
// yalnızca advanceStatus() / cancel() ile kurallara uygun şekilde değişir.
class Order {
private:
    static int nextId;          // tüm siparişler için ortak sayaç
    int id;
    int customerId;
    int shopId;
    std::vector<CartItem> items;   // fiyatlar CartItem içinde saklı: ürün fiyatı değişse de tutar değişmez
    double total;
    OrderStatus status;
    std::unique_ptr<Payment> payment;  // gerçek tür CashOnDelivery / CreditCard / DebitCard olabilir
    bool rated;

    void calculateTotal();

public:
    // Yeni sipariş: id otomatik verilir, durum Received
    Order(int customerId, int shopId, const std::vector<CartItem>& items, std::unique_ptr<Payment> payment);
    // Dosyadan okunan sipariş
    Order(int id, int customerId, int shopId, const std::vector<CartItem>& items,
          std::unique_ptr<Payment> payment, OrderStatus status, bool rated);

    int getId() const;
    int getCustomerId() const;
    int getShopId() const;
    const std::vector<CartItem>& getItems() const;
    double getTotal() const;
    OrderStatus getStatus() const;
    const Payment& getPayment() const;
    bool isRated() const;

    // Kontroller: işlem yapılamıyorsa uygun mesajla hata fırlatır.
    // Menüler işlemden ÖNCE sorabilsin diye ayrı fonksiyonlar; işlemler de bunları kullanır.
    void checkCanAdvance() const;
    void checkCanCancel() const;
    void checkCanRate() const;

    void advanceStatus();          // Received -> Preparing -> Shipped -> Delivered
    void cancel();                 // yalnızca Received / Preparing iken
    bool canAdvance() const;       // Received / Preparing / Shipped
    bool canBeCancelled() const;   // Received / Preparing
    bool isDelivered() const;
    void markAsRated();            // yalnızca teslim edilmiş ve daha önce puanlanmamışsa
};

#endif //PDKPROJECT_ORDER_H
