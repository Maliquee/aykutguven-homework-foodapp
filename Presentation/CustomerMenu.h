#ifndef PDKPROJECT_CUSTOMERMENU_H
#define PDKPROJECT_CUSTOMERMENU_H

#include <memory>
#include "Cart.h"
#include "CartService.h"
#include "Menu.h"
#include "OrderService.h"
#include "RatingService.h"
#include "ShopService.h"

// KALITIM: Menu'den türer, kendi seçeneklerini tanımlar
class CustomerMenu : public Menu {
private:
    int customerId;
    std::string customerName;
    Cart cart;   // sepet oturum boyunca bellekte tutulur
    ShopService& shopService;
    CartService& cartService;
    OrderService& orderService;
    RatingService& ratingService;

    void listShops() const;
    void browseShop();
    void manageCart();
    void printCart() const;
    void placeOrder();
    std::unique_ptr<Payment> choosePayment(double amount);
    void listMyOrders();
    void rateOrder();

protected:
    std::string getTitle() const override;
    void printOptions() const override;
    int getOptionCount() const override;
    void handleChoice(int choice) override;

public:
    CustomerMenu(int customerId, const std::string& customerName, ShopService& shopService,
                 CartService& cartService, OrderService& orderService, RatingService& ratingService);
};

#endif //PDKPROJECT_CUSTOMERMENU_H
