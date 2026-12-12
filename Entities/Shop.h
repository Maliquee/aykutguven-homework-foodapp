#ifndef PDKPROJECT_SHOP_H
#define PDKPROJECT_SHOP_H

#include <string>
#include <vector>
#include "Product.h"

class Shop {
private:
    int id;
    std::string name;
    int ownerId;                     // pointer yerine ID ile bağlantı
    std::vector<Product> products;
    int totalRating;                 // verilen puanların toplamı
    int ratingCount;
    int nextProductId;               // silinen ürünlerin ID'si tekrar kullanılmasın diye saklanır

public:
    Shop(int id, const std::string& name, int ownerId, int totalRating = 0, int ratingCount = 0,
         int nextProductId = 1);

    int getId() const;
    std::string getName() const;
    int getOwnerId() const;
    const std::vector<Product>& getProducts() const;
    int getTotalRating() const;
    int getRatingCount() const;

    Product* findProduct(int productId);   // bulunamazsa nullptr
    void addProduct(const Product& product);
    void removeProduct(int productId);
    int getNextProductId() const;

    double getAverageRating() const;
    void addRating(int score);             // 1-5 arası
};

#endif //PDKPROJECT_SHOP_H
