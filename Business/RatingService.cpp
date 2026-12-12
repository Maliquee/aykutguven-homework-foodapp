#include "RatingService.h"
#include <stdexcept>
using namespace std;

RatingService::RatingService(OrderRepository& orderRepository, ShopRepository& shopRepository)
    : orderRepository(orderRepository), shopRepository(shopRepository) {}

void RatingService::rateOrder(int customerId, int orderId, int score) {
    if (score < 1 || score > 5)
        throw invalid_argument("Rating must be between 1 and 5");

    Order* order = orderRepository.findById(orderId);
    if (order == nullptr || order->getCustomerId() != customerId)
        throw runtime_error("Order not found");

    Shop* shop = shopRepository.findById(order->getShopId());
    if (shop == nullptr)
        throw runtime_error("Shop no longer exists");

    // Teslim edilmemiş veya daha önce puanlanmışsa Order hata fırlatır
    order->markAsRated();
    shop->addRating(score);

    orderRepository.saveToFile();
    shopRepository.saveToFile();
}
