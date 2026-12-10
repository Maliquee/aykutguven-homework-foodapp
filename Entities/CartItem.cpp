#include "CartItem.h"
#include <stdexcept>
using namespace std;

CartItem::CartItem(int productId, string productName, double unitPrice, int quantity)
    : productId(productId), productName(productName), unitPrice(unitPrice), quantity(quantity) {}

int CartItem::getProductId() const {return productId;}
string CartItem::getProductName() const {return productName;}
double CartItem::getUnitPrice() const {return unitPrice;}
int CartItem::getQuantity() const {return quantity;}

void CartItem::setQuantity(int newQuantity) {
    if (newQuantity < 1)
        throw invalid_argument("Quantity must be greater than 0.");
    quantity = newQuantity;
}
double CartItem::getSubtotal() const {
    return unitPrice * quantity;
}
