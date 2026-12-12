#include "ShopOwnerMenu.h"
#include <iostream>
#include <stdexcept>
#include "InputHelper.h"
using namespace std;

ShopOwnerMenu::ShopOwnerMenu(int shopId, const string& ownerName, ShopService& shopService,
                             OrderService& orderService, AuthService& authService)
    : shopId(shopId), ownerName(ownerName), shopService(shopService),
      orderService(orderService), authService(authService) {}

string ShopOwnerMenu::getTitle() const {
    const Shop* shop = shopService.getShop(shopId);
    return "Shop Owner Menu - " + (shop != nullptr ? shop->getName() : ownerName);
}

void ShopOwnerMenu::printOptions() const {
    cout << "1. List products\n"
         << "2. Add product\n"
         << "3. Remove product\n"
         << "4. Update price\n"
         << "5. Add stock\n"
         << "6. View incoming orders\n"
         << "7. Advance order status\n"
         << "8. Cancel order\n"
         << "0. Logout\n";
}

int ShopOwnerMenu::getOptionCount() const { return 8; }

void ShopOwnerMenu::handleChoice(int choice) {
    switch (choice) {
        case 1: listProducts();  break;
        case 2: addProduct();    break;
        case 3: removeProduct(); break;
        case 4: updatePrice();   break;
        case 5: addStock();      break;
        case 6: listOrders();    break;
        case 7: advanceOrder();  break;
        case 8: cancelOrder();   break;
        default: break;
    }
}

void ShopOwnerMenu::listProducts() const {
    const Shop* shop = shopService.getShop(shopId);
    if (shop == nullptr)
        throw runtime_error("Shop not found");
    if (shop->getProducts().empty()) {
        cout << "No products yet.\n";
        return;
    }
    for (const Product& product : shop->getProducts()) {
        cout << "[" << product.getId() << "] " << product.getName() << " - " << product.getPrice()
             << " TL (stock: " << product.getStock() << ")\n";
    }
}

void ShopOwnerMenu::addProduct() {
    string name = InputHelper::readString("Product name: ");
    double price = InputHelper::readDouble("Price (TL): ", 0.01);
    int stock = InputHelper::readInt("Stock: ", 0, 100000);
    int productId = shopService.addProduct(shopId, name, price, stock);
    cout << "Product added with id " << productId << ".\n";
}

void ShopOwnerMenu::removeProduct() {
    listProducts();
    int productId = InputHelper::readInt("Product id to remove (0 = back): ", 0, 1000000);
    if (productId == 0)
        return;
    shopService.removeProduct(shopId, productId);
    cout << "Product removed.\n";
}

void ShopOwnerMenu::updatePrice() {
    listProducts();
    int productId = InputHelper::readInt("Product id (0 = back): ", 0, 1000000);
    if (productId == 0)
        return;
    double price = InputHelper::readDouble("New price (TL): ", 0.01);
    shopService.updatePrice(shopId, productId, price);
    cout << "Price updated.\n";
}

void ShopOwnerMenu::addStock() {
    listProducts();
    int productId = InputHelper::readInt("Product id (0 = back): ", 0, 1000000);
    if (productId == 0)
        return;
    int amount = InputHelper::readInt("Amount to add: ", 1, 100000);
    shopService.addStock(shopId, productId, amount);
    cout << "Stock updated.\n";
}

void ShopOwnerMenu::listOrders() {
    vector<const Order*> orders = orderService.getShopOrders(shopId);
    if (orders.empty()) {
        cout << "No orders yet.\n";
        return;
    }
    for (const Order* order : orders) {
        const User* customer = authService.getUserById(order->getCustomerId());
        cout << "\nCustomer: " << (customer != nullptr ? customer->getName() : "(deleted user)");
        if (customer != nullptr)
            cout << " | " << customer->getDetails();   // müşteri için adres
        cout << "\n";
        printOrder(*order);
    }
}

void ShopOwnerMenu::advanceOrder() {
    listOrders();
    int orderId = InputHelper::readInt("Order id (0 = back): ", 0, 1000000);
    if (orderId == 0)
        return;
    orderService.advanceOrderStatus(shopId, orderId);
    cout << "Order status updated.\n";
}

void ShopOwnerMenu::cancelOrder() {
    listOrders();
    int orderId = InputHelper::readInt("Order id to cancel (0 = back): ", 0, 1000000);
    if (orderId == 0)
        return;
    if (!InputHelper::readYesNo("Are you sure you want to cancel this order?"))
        return;
    orderService.cancelOrder(shopId, orderId);
    cout << "Order cancelled. Stock has been restored.\n";
}
