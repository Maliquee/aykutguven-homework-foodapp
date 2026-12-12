#include "Cart.h"
#include <stdexcept>
using namespace std;

Cart::Cart() : shopId(-1) {}

void Cart::addItem(int shopId, const Product& product,int quantity) {
    if (quantity < 1)
        throw invalid_argument("Quantity must be greater than 0");

    if (!isEmpty() && this->shopId != shopId)
        throw runtime_error("Cart contains products from another shop");

    for (CartItem& item : items) {
        if (item.getProductId()== product.getId()) {
            item.setQuantity(item.getQuantity() + quantity);
            return;
        }
    }
    items.push_back(CartItem(product.getId(),product.getName(),product.getPrice(),quantity));
    this->shopId = shopId;
}

void Cart::removeItem(int productId) {
    for (size_t i =0; i<items.size(); i++) {
        if (items[i].getProductId() == productId) {
            items.erase(items.begin() + i);
            break;
        }
    }
    if (items.empty())
        shopId = -1;
}

void Cart::updateQuantity(int productId, int newQuantity) {
    for (CartItem& item : items) {
        if (item.getProductId() == productId) {
            item.setQuantity(newQuantity);
            return;
        }
    }
    throw runtime_error("Product is not in cart");
}
void Cart::clear() {
    items.clear();
    shopId = -1;
}

int Cart::getShopId() const {return shopId;}

const vector<CartItem>& Cart::getItems() const {return items;}

int Cart::getQuantityOf(int productId) const {
    for (const CartItem& item : items) {
        if (item.getProductId() == productId)
            return item.getQuantity();
    }
    return 0;
}
double Cart::getTotal() const {
    double total = 0;
    for (const CartItem& item : items) {
        total += item.getSubtotal();
    }
    return total;
}

bool Cart::isEmpty() const {
    return items.empty();
}