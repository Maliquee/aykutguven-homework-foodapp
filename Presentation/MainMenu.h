#ifndef PDKPROJECT_MAINMENU_H
#define PDKPROJECT_MAINMENU_H

#include "AuthService.h"
#include "CartService.h"
#include "Menu.h"
#include "OrderService.h"
#include "RatingService.h"
#include "ShopService.h"

// Giriş / kayıt menüsü. Giriş yapan kullanıcının rolüne göre doğru menüyü açar.
class MainMenu : public Menu {
private:
    AuthService& authService;
    ShopService& shopService;
    CartService& cartService;
    OrderService& orderService;
    RatingService& ratingService;

    void login();
    void registerCustomer();

protected:
    std::string getTitle() const override;
    void printOptions() const override;
    int getOptionCount() const override;
    void handleChoice(int choice) override;

public:
    MainMenu(AuthService& authService, ShopService& shopService, CartService& cartService,
             OrderService& orderService, RatingService& ratingService);
};

#endif //PDKPROJECT_MAINMENU_H
