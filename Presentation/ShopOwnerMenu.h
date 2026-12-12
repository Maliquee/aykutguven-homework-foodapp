#ifndef PDKPROJECT_SHOPOWNERMENU_H
#define PDKPROJECT_SHOPOWNERMENU_H

#include "AuthService.h"
#include "Menu.h"
#include "OrderService.h"
#include "ShopService.h"

class ShopOwnerMenu : public Menu {
private:
    int shopId;
    std::string ownerName;
    ShopService& shopService;
    OrderService& orderService;
    AuthService& authService;   // siparişi veren müşterinin adını göstermek için

    void listProducts() const;
    void addProduct();
    void removeProduct();
    void updatePrice();
    void addStock();
    void listOrders();
    void advanceOrder();
    void cancelOrder();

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
