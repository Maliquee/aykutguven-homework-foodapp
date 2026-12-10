#include "Product.h"
#include <stdexcept>
using namespace std;

Product::Product(int id, string name, double price, int stock)
    : id(id), name(name), price(price), stock(stock) {}

int Product::getId() const { return id; }
string Product::getName() const { return name; }
double Product::getPrice() const { return price; }
int Product::getStock() const { return stock; }

void Product::setPrice(double newPrice) {
    if (newPrice <= 0)
        throw invalid_argument("Price must be greater than 0");
    price = newPrice;
}

bool Product::isInStock(int quantity) const {
    return stock >= quantity;
}

void Product::decreaseStock(int quantity) {
    if (!isInStock(quantity))
        throw runtime_error("Not enough stock");
    stock -= quantity;
}

void Product::increaseStock(int quantity) {
    stock += quantity;
}
