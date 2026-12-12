#ifndef PDKPROJECT_SHOPOWNERMENU_H
#define PDKPROJECT_SHOPOWNERMENU_H

#include <vector>
#include "AuthService.h"
#include "Menu.h"
#include "OrderService.h"
#include "ShopService.h"

// Ana menüde iki seçenek var; işlemler ilgili ekranın (ürünler / siparişler) içinde yapılır
class ShopOwnerMenu : public Menu {
private:
    int shopId;
    std::string ownerName;
    ShopService& shopService;
    OrderService& orderService;
    AuthService& authService;   // siparişi veren müşterinin adını göstermek için

    // Ürünler ekranı
    void manageProducts();
    bool listProducts() const;   // ürün yoksa false
    int askProductId(const std::string& prompt);   // geçerli bir ID girilene kadar sorar, 0 = geri
    void addProduct();
    void removeProduct();
    void updatePrice();
    void addStock();

    // Siparişler ekranı
    void showIncomingOrders();
    bool listOrders();           // sipariş yoksa false
    int askOrderId(const std::string& prompt, bool forCancel);
    void advanceOrder(const std::vector<const Order*>& advanceableOrders);
    void cancelOrder(const std::vector<const Order*>& cancellableOrders);

protected:
    std::string getTitle() const override;
    void printOptions() const override;
    int getOptionCount() const override;
    void handleChoice(int choice) override;

public:
    ShopOwnerMenu(int shopId, const std::string& ownerName, ShopService& shopService,
                  OrderService& orderService, AuthService& authService);
};

#endif //PDKPROJECT_SHOPOWNERMENU_H
