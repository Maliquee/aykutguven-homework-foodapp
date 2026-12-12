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

bool ShopOwnerMenu::listProducts() const {
    const Shop* shop = shopService.getShop(shopId);
    if (shop == nullptr)
        throw runtime_error("Shop not found");
    if (shop->getProducts().empty()) {
        cout << "No products yet.\n";
        return false;
    }
    for (const Product& product : shop->getProducts()) {
        cout << "[" << product.getId() << "] " << product.getName() << " - " << product.getPrice()
             << " TL (stock: " << product.getStock() << ")\n";
    }
    return true;
}

int ShopOwnerMenu::askProductId(const string& prompt) {
    if (!listProducts())
        return 0;
    while (true) {
        int productId = InputHelper::readInt(prompt, 0, 1000000);
        if (productId == 0)
            return 0;
        try {
            shopService.ensureProductExists(shopId, productId);
            return productId;
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";   // hatalıysa aynı soru tekrar sorulur
        }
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
    int productId = askProductId("Product id to remove (0 = back): ");
    if (productId == 0)
        return;
    shopService.removeProduct(shopId, productId);
    cout << "Product removed.\n";
}

void ShopOwnerMenu::updatePrice() {
    int productId = askProductId("Product id (0 = back): ");
    if (productId == 0)
        return;
    double price = InputHelper::readDouble("New price (TL): ", 0.01);
    shopService.updatePrice(shopId, productId, price);
    cout << "Price updated.\n";
}

void ShopOwnerMenu::addStock() {
    int productId = askProductId("Product id (0 = back): ");
    if (productId == 0)
        return;
    int amount = InputHelper::readInt("Amount to add: ", 1, 100000);
    shopService.addStock(shopId, productId, amount);
    cout << "Stock updated.\n";
}

bool ShopOwnerMenu::listOrders() {
    vector<const Order*> orders = orderService.getShopOrders(shopId);
    if (orders.empty()) {
        cout << "No orders yet.\n";
        return false;
    }
    for (const Order* order : orders) {
        const User* customer = authService.getUserById(order->getCustomerId());
        cout << "\nCustomer: " << (customer != nullptr ? customer->getName() : "(deleted user)");
        if (customer != nullptr)
            cout << " | " << customer->getDetails();   // müşteri için adres
        cout << "\n";
        printOrder(*order);
    }
    return true;
}

// forCancel: true ise iptal edilebilirlik, false ise ilerletilebilirlik kontrol edilir
int ShopOwnerMenu::askOrderId(const string& prompt, bool forCancel) {
    if (!listOrders())
        return 0;
    while (true) {
        int orderId = InputHelper::readInt(prompt, 0, 1000000);
        if (orderId == 0)
            return 0;
        try {
            if (forCancel)
                orderService.ensureCanCancel(shopId, orderId);
            else
                orderService.ensureCanAdvance(shopId, orderId);
            return orderId;
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
}

void ShopOwnerMenu::advanceOrder() {
    int orderId = askOrderId("Order id (0 = back): ", false);
    if (orderId == 0)
        return;
    orderService.advanceOrderStatus(shopId, orderId);
    cout << "Order status updated.\n";
}

void ShopOwnerMenu::cancelOrder() {
    int orderId = askOrderId("Order id to cancel (0 = back): ", true);
    if (orderId == 0)
        return;
    if (!InputHelper::readYesNo("Are you sure you want to cancel this order?"))
        return;
    orderService.cancelOrder(shopId, orderId);
    cout << "Order cancelled. Stock has been restored.\n";
}
