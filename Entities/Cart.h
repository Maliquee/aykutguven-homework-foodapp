
#ifndef PDKPROJECT_CART_H
#define PDKPROJECT_CART_H

#include <vector>
#include "CartItem.h"
#include "Product.h"

class Cart {
    private:
    int shopId;
    std::vector<CartItem> items;

    public:
    Cart();

    void addItem(int shopId, const Product& product ,int quantity);
    void removeItem(int productId);
    void updateQuantity(int productId, int newQuantity);
    void clear();

    int getShopId() const;
    const std::vector<CartItem>& getItems() const;
    int getQuantityOf(int productId) const;
    double getTotal() const;
    bool isEmpty() const;

};


#endif //PDKPROJECT_CART_H
