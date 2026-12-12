#include "MainMenu.h"
#include <iostream>
#include <memory>
#include <stdexcept>
#include "AdminMenu.h"
#include "CustomerMenu.h"
#include "InputHelper.h"
#include "ShopOwnerMenu.h"
using namespace std;

MainMenu::MainMenu(AuthService& authService, ShopService& shopService, CartService& cartService,
                   OrderService& orderService, RatingService& ratingService)
    : authService(authService), shopService(shopService), cartService(cartService),
      orderService(orderService), ratingService(ratingService) {}

string MainMenu::getTitle() const { return "Food Order App"; }

void MainMenu::printOptions() const {
    cout << "1. Login\n"
         << "2. Register as customer\n"
         << "0. Exit\n";
}

int MainMenu::getOptionCount() const { return 2; }

void MainMenu::handleChoice(int choice) {
    if (choice == 1)
        login();
    else if (choice == 2)
        registerCustomer();
}

void MainMenu::login() {
    string email = InputHelper::readString("Email: ");
    string password = InputHelper::readString("Password: ");
    const User* user = authService.login(email, password);
    cout << "Welcome, " << user->getName() << "!\n";

    // Rol'e göre uygun menü oluşturulur; hepsi Menu pointer'ı ile tutulur (ÇOK BİÇİMLİLİK)
    unique_ptr<Menu> menu;
    string role = user->getRole();
    if (role == "Customer") {
        menu = make_unique<CustomerMenu>(user->getId(), user->getName(), shopService,
                                         cartService, orderService, ratingService);
    } else if (role == "ShopOwner") {
        const Shop* shop = shopService.getShopOfOwner(user->getId());
        if (shop == nullptr)
            throw runtime_error("No shop is assigned to this account");
        menu = make_unique<ShopOwnerMenu>(shop->getId(), user->getName(), shopService,
                                          orderService, authService);
    } else {
        menu = make_unique<AdminMenu>(user->getName(), shopService, authService);
    }

    menu->run();
    cout << "Logged out.\n";
}

void MainMenu::registerCustomer() {
    string name = InputHelper::readString("Name: ");
    string email = InputHelper::readString("Email: ");
    string password = InputHelper::readString("Password (min 4 characters): ");
    string address = InputHelper::readString("Address: ");
    authService.registerCustomer(name, email, password, address);
    cout << "Registration successful. You can now log in.\n";
}
