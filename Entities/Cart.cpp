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
