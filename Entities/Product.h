#pragma once
#include <string>

class Product {
private:
    int id;
    std::string name;
    double price;
    int stock;

public:
    Product(int id, std::string name, double price, int stock);

    int getId() const;
    std::string getName() const;
    double getPrice() const;
    int getStock() const;

    void setPrice(double newPrice);

    bool isInStock(int quantity) const;
    void decreaseStock(int quantity);
    void increaseStock(int quantity);
};
