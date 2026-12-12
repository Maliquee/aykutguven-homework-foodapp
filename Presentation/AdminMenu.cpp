#include "AdminMenu.h"
#include <exception>
#include <iostream>
#include "InputHelper.h"
using namespace std;

AdminMenu::AdminMenu(const string& adminName, ShopService& shopService, AuthService& authService)
    : adminName(adminName), shopService(shopService), authService(authService) {}

string AdminMenu::getTitle() const { return "Admin Menu - " + adminName; }

void AdminMenu::printOptions() const {
    cout << "1. Manage shops\n"
         << "2. List all users\n"
         << "0. Logout\n";
}

int AdminMenu::getOptionCount() const { return 2; }

void AdminMenu::handleChoice(int choice) {
    switch (choice) {
        case 1: manageShops(); break;
        case 2: listUsers();   break;
        default: break;
    }
}

void AdminMenu::manageShops() {
    // Her işlemden sonra liste güncel haliyle yeniden gösterilir; 0 ile ana menüye dönülür
    while (true) {
        cout << "\n--- Shops ---\n";
        bool hasShops = listShops();

        cout << "\n1. Add shop\n";
        if (hasShops)   // silme yalnızca mağaza varsa anlamlı
            cout << "2. Delete shop\n";
        cout << "0. Back\n";

        int choice = InputHelper::readInt("Choice: ", 0, hasShops ? 2 : 1);
        if (choice == 0)
            return;

        // Hata olursa (ör. kayıtlı email) ana menüye atılmaz, mağazalar ekranında kalınır
        try {
            if (choice == 1)
                addShop();
            else
                deleteShop();
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
}

bool AdminMenu::listShops() {
    const vector<Shop>& shops = shopService.getAllShops();
    if (shops.empty()) {
        cout << "No shops yet.\n";
        return false;
    }
    for (const Shop& shop : shops) {
        const User* owner = authService.getUserById(shop.getOwnerId());
        cout << "[" << shop.getId() << "] " << shop.getName()
             << " | Owner: " << (owner != nullptr ? owner->getName() : "-")
             << " | Products: " << shop.getProducts().size()
             << " | Rating: " << shop.getAverageRating() << "\n";
    }
    return true;
}

void AdminMenu::addShop() {
    string shopName = InputHelper::readString("Shop name: ");
    cout << "Owner account for this shop:\n";
    string ownerName = InputHelper::readString("Owner name: ");
    string email = InputHelper::readString("Owner email: ");
    string password = InputHelper::readString("Owner password: ");
    int shopId = shopService.createShop(shopName, ownerName, email, password);
    cout << "Shop created with id " << shopId << ".\n";
}

int AdminMenu::askShopId(const string& prompt) {
    while (true) {
        int shopId = InputHelper::readInt(prompt, 0, 1000000);
        if (shopId == 0)
            return 0;
        try {
            shopService.ensureShopExists(shopId);
            return shopId;
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";   // hatalıysa aynı soru tekrar sorulur
        }
    }
}

void AdminMenu::deleteShop() {
    int shopId = askShopId("Shop id to delete (0 = back): ");
    if (shopId == 0)
        return;

    string name = shopService.getShop(shopId)->getName();
    if (!InputHelper::readYesNo("Are you sure you want to delete '" + name
                                + "'? Its owner account will be deleted and active orders cancelled.")) {
        cout << "Shop was not deleted.\n";
        return;
    }
    shopService.deleteShop(shopId);
    cout << "'" << name << "' deleted.\n";
}

// ÇOK BİÇİMLİLİK: getRole() ve getDetails() her kullanıcı türü için farklı sonuç verir
void AdminMenu::listUsers() const {
    for (const User* user : authService.getAllUsers()) {
        cout << "[" << user->getId() << "] " << user->getName() << " <" << user->getEmail() << ">"
             << " | " << user->getRole() << " | " << user->getDetails() << "\n";
    }
}
