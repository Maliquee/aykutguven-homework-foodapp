#ifndef PDKPROJECT_ADMINMENU_H
#define PDKPROJECT_ADMINMENU_H

#include "AuthService.h"
#include "Menu.h"
#include "ShopService.h"

// Ana menüde iki seçenek var; mağaza ekleme / silme "Manage shops" ekranının içinde yapılır
class AdminMenu : public Menu {
private:
    std::string adminName;
    ShopService& shopService;
    AuthService& authService;

    void manageShops();
    bool listShops();   // mağaza yoksa false
    int askShopId(const std::string& prompt);   // geçerli bir ID girilene kadar sorar, 0 = geri
    void addShop();
    void deleteShop();
    void listUsers() const;

protected:
    std::string getTitle() const override;
    void printOptions() const override;
    int getOptionCount() const override;
    void handleChoice(int choice) override;

public:
    AdminMenu(const std::string& adminName, ShopService& shopService, AuthService& authService);
};

#endif //PDKPROJECT_ADMINMENU_H
