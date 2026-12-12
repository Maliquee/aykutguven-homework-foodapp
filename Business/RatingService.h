#ifndef PDKPROJECT_RATINGSERVICE_H
#define PDKPROJECT_RATINGSERVICE_H

#include <vector>
#include "OrderRepository.h"
#include "ShopRepository.h"

// Müşterinin teslim edilen siparişi için mağazaya puan vermesi
class RatingService {
private:
    OrderRepository& orderRepository;
    ShopRepository& shopRepository;

    // Puanlanabilir siparişi döndürür; değilse uygun mesajla hata fırlatır.
    // ensureCanRate ve rateOrder aynı kontrolü kullansın diye tek yerde yazıldı.
    Order& getRateableOrder(int customerId, int orderId);

public:
    RatingService(OrderRepository& orderRepository, ShopRepository& shopRepository);

    std::vector<const Order*> getRateableOrders(int customerId);   // teslim edilmiş, puanlanmamış
    void ensureCanRate(int customerId, int orderId);
    void rateOrder(int customerId, int orderId, int score);
};

#endif //PDKPROJECT_RATINGSERVICE_H
