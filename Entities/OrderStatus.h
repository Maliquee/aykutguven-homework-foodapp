#ifndef PDKPROJECT_ORDERSTATUS_H
#define PDKPROJECT_ORDERSTATUS_H

#include <string>

// Siparişin durumları. Sıra önemli: sipariş bu sırayla, adım atlamadan ilerler.
enum class OrderStatus { Received, Preparing, Shipped, Delivered, Cancelled };

// Durumu ekranda gösterilecek metne çevirir
std::string statusToString(OrderStatus status);

#endif //PDKPROJECT_ORDERSTATUS_H
