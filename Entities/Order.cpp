#include "Order.h"
#include <stdexcept>
#include <utility>
using namespace std;

int Order::nextId = 1;

Order::Order(int customerId, int shopId, const vector<CartItem>& items, unique_ptr<Payment> payment)
    : id(nextId++), customerId(customerId), shopId(shopId), items(items), total(0),
      status(OrderStatus::Received), payment(std::move(payment)), rated(false) {
    if (this->items.empty())
        throw invalid_argument("Order must contain at least one item");
    if (!this->payment)
        throw invalid_argument("Order must have a payment method");
    calculateTotal();
}

Order::Order(int id, int customerId, int shopId, const vector<CartItem>& items,
             unique_ptr<Payment> payment, OrderStatus status, bool rated)
    : id(id), customerId(customerId), shopId(shopId), items(items), total(0),
      status(status), payment(std::move(payment)), rated(rated) {
    if (!this->payment)
        throw invalid_argument("Order must have a payment method");
    // Dosyadan okunan en büyük id'den sonra devam edilsin
    if (id >= nextId)
        nextId = id + 1;
    calculateTotal();
}

void Order::calculateTotal() {
    total = 0;
    for (const CartItem& item : items)
        total += item.getSubtotal();
}

int Order::getId() const { return id; }
int Order::getCustomerId() const { return customerId; }
int Order::getShopId() const { return shopId; }
const vector<CartItem>& Order::getItems() const { return items; }
double Order::getTotal() const { return total; }
OrderStatus Order::getStatus() const { return status; }
const Payment& Order::getPayment() const { return *payment; }
bool Order::isRated() const { return rated; }

void Order::checkCanAdvance() const {
    if (status == OrderStatus::Delivered)
        throw runtime_error("Order is already delivered");
    if (status == OrderStatus::Cancelled)
        throw runtime_error("Cancelled order cannot be updated");
}

void Order::checkCanCancel() const {
    if (!canBeCancelled())
        throw runtime_error("Only received or preparing orders can be cancelled");
}

void Order::checkCanRate() const {
    if (!isDelivered())
        throw runtime_error("Only delivered orders can be rated");
    if (rated)
        throw runtime_error("This order has already been rated");
}

void Order::advanceStatus() {
    checkCanAdvance();
    switch (status) {
        case OrderStatus::Received:  status = OrderStatus::Preparing; break;
        case OrderStatus::Preparing: status = OrderStatus::Shipped;   break;
        case OrderStatus::Shipped:   status = OrderStatus::Delivered; break;
        case OrderStatus::Delivered:   // checkCanAdvance bu durumları zaten engelledi
        case OrderStatus::Cancelled:
            break;
    }
}

bool Order::canAdvance() const {
    return status == OrderStatus::Received || status == OrderStatus::Preparing
        || status == OrderStatus::Shipped;
}

bool Order::canBeCancelled() const {
    return status == OrderStatus::Received || status == OrderStatus::Preparing;
}

void Order::cancel() {
    checkCanCancel();
    status = OrderStatus::Cancelled;
}

bool Order::isDelivered() const { return status == OrderStatus::Delivered; }

void Order::markAsRated() {
    checkCanRate();
    rated = true;
}
