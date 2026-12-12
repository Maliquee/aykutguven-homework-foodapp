#include "OrderStatus.h"
using namespace std;

string statusToString(OrderStatus status) {
    switch (status) {
        case OrderStatus::Received:  return "Received";
        case OrderStatus::Preparing: return "Preparing";
        case OrderStatus::Shipped:   return "Shipped";
        case OrderStatus::Delivered: return "Delivered";
        case OrderStatus::Cancelled: return "Cancelled";
    }
    return "Unknown";
}
