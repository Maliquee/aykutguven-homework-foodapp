#include "AdminMenu.h"
#include <exception>
#include <iostream>
#include "InputHelper.h"
using namespace std;

AdminMenu::AdminMenu(const string& adminName, ShopService& shopService, AuthService& authService)
    : adminName(adminName), shopService(shopService), authService(authService) {}

string AdminMenu::getTitle() const { return "Admin Menu - " + adminName; }

void AdminMenu::printOptions() const {
    cout << "1. List shops\n"
         << "2. Add shop\n"
         << "3. Delete shop\n"
         << "4. List all users\n"
         << "0. Logout\n";
}

int AdminMenu::getOptionCount() const { return 4; }

void AdminMenu::handleChoice(int choice) {
    switch (choice) {
        case 1: listShops();  break;
        case 2: addShop();    break;
        case 3: deleteShop(); break;
        case 4: listUsers();  break;
        default: break;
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

void AdminMenu::deleteShop() {
    if (!listShops())
        return;

    // Geçerli bir mağaza girilene kadar tekrar sorulur
    int shopId;
    while (true) {
        shopId = InputHelper::readInt("Shop id to delete (0 = back): ", 0, 1000000);
        if (shopId == 0)
            return;
        try {
            shopService.ensureShopExists(shopId);
            break;
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
    if (!InputHelper::readYesNo("The shop and its owner account will be deleted. Continue?"))
        return;
    shopService.deleteShop(shopId);
    cout << "Shop deleted.\n";
}

// ÇOK BİÇİMLİLİK: getRole() ve getDetails() her kullanıcı türü için farklı sonuç verir
void AdminMenu::listUsers() const {
    for (const User* user : authService.getAllUsers()) {
        cout << "[" << user->getId() << "] " << user->getName() << " <" << user->getEmail() << ">"
             << " | " << user->getRole() << " | " << user->getDetails() << "\n";
    }
}
