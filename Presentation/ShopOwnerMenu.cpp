#include "ShopOwnerMenu.h"
#include <exception>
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
    cout << "1. Manage products\n"
         << "2. View incoming orders\n"
         << "0. Logout\n";
}

int ShopOwnerMenu::getOptionCount() const { return 2; }

void ShopOwnerMenu::handleChoice(int choice) {
    switch (choice) {
        case 1: manageProducts();     break;
        case 2: showIncomingOrders(); break;
        default: break;
    }
}

// ===================== Ürünler =====================

void ShopOwnerMenu::manageProducts() {
    // Her işlemden sonra liste güncel haliyle yeniden gösterilir; 0 ile ana menüye dönülür
    while (true) {
        cout << "\n--- Products ---\n";
        bool hasProducts = listProducts();

        cout << "\n1. Add product\n";
        if (hasProducts) {   // silme / güncelleme yalnızca ürün varsa anlamlı
            cout << "2. Remove product\n"
                 << "3. Update price\n"
                 << "4. Add stock\n";
        }
        cout << "0. Back\n";

        int choice = InputHelper::readInt("Choice: ", 0, hasProducts ? 4 : 1);
        if (choice == 0)
            return;

        // Hata olursa ana menüye atılmaz, ürünler ekranında kalınır
        try {
            switch (choice) {
                case 1: addProduct();    break;
                case 2: removeProduct(); break;
                case 3: updatePrice();   break;
                case 4: addStock();      break;
                default: break;
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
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
    while (true) {
        int productId = InputHelper::readInt(prompt, 0, 1000000);
        if (productId == 0)
            return 0;
        try {
            shopService.getProduct(shopId, productId);   // yoksa hata fırlatır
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

    string name = shopService.getProduct(shopId, productId).getName();
    if (!InputHelper::readYesNo("Are you sure you want to remove '" + name + "'?")) {
        cout << "Product was not removed.\n";
        return;
    }
    shopService.removeProduct(shopId, productId);
    cout << "'" << name << "' removed.\n";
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

// ===================== Siparişler =====================

void ShopOwnerMenu::showIncomingOrders() {
    while (true) {
        cout << "\n--- Incoming orders ---\n";
        if (!listOrders())
            return;

        // Hangi siparişlerin ilerletilip iptal edilebileceğine servis karar verir
        vector<const Order*> advanceableOrders = orderService.getAdvanceableOrders(shopId);
        vector<const Order*> cancellableOrders = orderService.getCancellableOrders(shopId);

        // Seçenekler yalnızca uygun sipariş varsa gösterilir; numaralar görünenlere göre verilir
        int optionCount = 0;
        int advanceOption = -1;
        int cancelOption = -1;
        cout << "\n";
        if (!advanceableOrders.empty()) {
            advanceOption = ++optionCount;
            cout << advanceOption << ". Advance order status\n";
        }
        if (!cancellableOrders.empty()) {
            cancelOption = ++optionCount;
            cout << cancelOption << ". Cancel order\n";
        }
        cout << "0. Back\n";

        int choice = InputHelper::readInt("Choice: ", 0, optionCount);
        if (choice == 0)
            return;

        // Hata olursa ana menüye atılmaz, siparişler ekranında kalınır
        try {
            if (choice == advanceOption)
                advanceOrder(advanceableOrders);
            else if (choice == cancelOption)
                cancelOrder(cancellableOrders);
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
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
            cout << "Error: " << e.what() << "\n";   // hatalıysa aynı soru tekrar sorulur
        }
    }
}

void ShopOwnerMenu::advanceOrder(const vector<const Order*>& advanceableOrders) {
    printOrderIds("Orders that can be advanced: ", advanceableOrders);
    int orderId = askOrderId("Order id to advance (0 = back): ", false);
    if (orderId == 0)
        return;

    string oldStatus = statusToString(orderService.getShopOrder(shopId, orderId).getStatus());
    orderService.advanceOrderStatus(shopId, orderId);
    string newStatus = statusToString(orderService.getShopOrder(shopId, orderId).getStatus());
    cout << "Order #" << orderId << ": " << oldStatus << " -> " << newStatus << "\n";
}

void ShopOwnerMenu::cancelOrder(const vector<const Order*>& cancellableOrders) {
    printOrderIds("Orders that can be cancelled: ", cancellableOrders);
    int orderId = askOrderId("Order id to cancel (0 = back): ", true);
    if (orderId == 0)
        return;

    if (!InputHelper::readYesNo("Are you sure you want to cancel order #" + to_string(orderId)
                                + "? Stock will be restored.")) {
        cout << "Order was not cancelled.\n";
        return;
    }
    orderService.cancelOrder(shopId, orderId);
    cout << "Order #" << orderId << " cancelled. Stock has been restored.\n";
}
