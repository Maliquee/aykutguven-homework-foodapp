#include "Shop.h"
#include <stdexcept>
using namespace std;

Shop::Shop(int id, const string& name, int ownerId, int totalRating, int ratingCount, int nextProductId)
    : id(id), name(name), ownerId(ownerId), totalRating(totalRating), ratingCount(ratingCount),
      nextProductId(nextProductId) {}

int Shop::getId() const { return id; }
string Shop::getName() const { return name; }
int Shop::getOwnerId() const { return ownerId; }
const vector<Product>& Shop::getProducts() const { return products; }
int Shop::getTotalRating() const { return totalRating; }
int Shop::getRatingCount() const { return ratingCount; }

Product* Shop::findProduct(int productId) {
    for (Product& product : products) {
        if (product.getId() == productId)
            return &product;
    }
    return nullptr;   // bulunamama durumu döngüden sonra
}

void Shop::addProduct(const Product& product) {
    if (findProduct(product.getId()) != nullptr)
        throw invalid_argument("A product with this id already exists");
    products.push_back(product);
    if (product.getId() >= nextProductId)
        nextProductId = product.getId() + 1;
}

void Shop::removeProduct(int productId) {
    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].getId() == productId) {
            products.erase(products.begin() + i);
            return;
        }
    }
    throw runtime_error("Product not found");
}

// Sayaç hiç geri gitmez: ürün silinse bile ID'si başka ürüne verilmez
int Shop::getNextProductId() const { return nextProductId; }

double Shop::getAverageRating() const {
    if (ratingCount == 0)
        return 0;
    return static_cast<double>(totalRating) / ratingCount;
}

void Shop::addRating(int score) {
    if (score < 1 || score > 5)
        throw invalid_argument("Rating must be between 1 and 5");
    totalRating += score;
    ratingCount++;
}
