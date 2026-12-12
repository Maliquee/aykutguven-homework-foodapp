#ifndef PDKPROJECT_SHOPSERVICE_H
#define PDKPROJECT_SHOPSERVICE_H

#include <string>
#include <vector>
#include "AuthService.h"
#include "OrderService.h"
#include "ShopRepository.h"

// Mağaza ve ürün yönetimi (Admin ve ShopOwner işlemleri)
class ShopService {
private:
    ShopRepository& shopRepository;
    AuthService& authService;      // mağaza sahibi hesabı oluşturmak / silmek için
    OrderService& orderService;    // mağaza silinirken aktif siparişleri iptal etmek için

    Shop& getShopOrThrow(int shopId);
    Product& getProductOrThrow(int shopId, int productId);

public:
    ShopService(ShopRepository& shopRepository, AuthService& authService, OrderService& orderService);

    const std::vector<Shop>& getAllShops() const;
    const Shop* getShop(int shopId);
    const Shop* getShopOfOwner(int ownerId);

    // Menü ID sorarken kullanır: bulunamazsa hata fırlatır
    void ensureShopExists(int shopId);
    const Product& getProduct(int shopId, int productId);

    // Admin: mağaza + sahibinin hesabı birlikte oluşturulur / silinir
    int createShop(const std::string& shopName, const std::string& ownerName,
                   const std::string& ownerEmail, const std::string& ownerPassword);
    void deleteShop(int shopId);

    // ShopOwner: ürün işlemleri
    int addProduct(int shopId, const std::string& name, double price, int stock);
    void removeProduct(int shopId, int productId);
    void updatePrice(int shopId, int productId, double newPrice);
    void addStock(int shopId, int productId, int amount);
};

#endif //PDKPROJECT_SHOPSERVICE_H
