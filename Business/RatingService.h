#ifndef PDKPROJECT_RATINGSERVICE_H
#define PDKPROJECT_RATINGSERVICE_H

#include "OrderRepository.h"
#include "ShopRepository.h"

// Müşterinin teslim edilen siparişi için mağazaya puan vermesi
class RatingService {
private:
    OrderRepository& orderRepository;
    ShopRepository& shopRepository;

public:
    RatingService(OrderRepository& orderRepository, ShopRepository& shopRepository);

    void rateOrder(int customerId, int orderId, int score);
};

#endif //PDKPROJECT_RATINGSERVICE_H
