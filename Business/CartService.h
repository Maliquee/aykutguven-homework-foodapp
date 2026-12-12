#ifndef PDKPROJECT_CARTSERVICE_H
#define PDKPROJECT_CARTSERVICE_H

#include "Cart.h"
#include "ShopRepository.h"

// Sepet işlemleri: stok kontrolü için mağaza bilgisine ihtiyaç duyar
class CartService {
private:
    ShopRepository& shopRepository;

    Product& getProductOrThrow(int shopId, int productId);

public:
    explicit CartService(ShopRepository& shopRepository);

    void ensureInCart(const Cart& cart, int productId) const;   // sepette yoksa hata fırlatır
    void addToCart(Cart& cart, int shopId, int productId, int quantity);
    void updateQuantity(Cart& cart, int productId, int newQuantity);
    void removeFromCart(Cart& cart, int productId);
};

#endif //PDKPROJECT_CARTSERVICE_H
