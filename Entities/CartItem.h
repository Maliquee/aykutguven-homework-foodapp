//
// Created by Enes Malik Kaya on 10.12.2026.
//

#ifndef PDKPROJECT_CARTITEM_H
#define PDKPROJECT_CARTITEM_H
#include <string>


class CartItem {
private:
    int productId;
    std::string productName;
    double unitPrice;
    int quantity;

public:
    CartItem(int productId, std::string productName, double unitPrice, int quantity);

    int getProductId() const;
    std::string getProductName() const;
    double getUnitPrice() const;
    int getQuantity() const;

    void setQuantity(int newQuantity);

    double getSubtotal() const;
};

#endif //PDKPROJECT_CARTITEM_H
