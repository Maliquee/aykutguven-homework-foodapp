#include "CustomerMenu.h"
#include <iostream>
#include <stdexcept>
#include <utility>
#include "CardPayment.h"
#include "CashOnDelivery.h"
#include "CreditCard.h"
#include "DebitCard.h"
#include "InputHelper.h"
using namespace std;

CustomerMenu::CustomerMenu(int customerId, const string& customerName, ShopService& shopService,
                           CartService& cartService, OrderService& orderService, RatingService& ratingService)
    : customerId(customerId), customerName(customerName), shopService(shopService),
      cartService(cartService), orderService(orderService), ratingService(ratingService) {}

string CustomerMenu::getTitle() const { return "Customer Menu - " + customerName; }

void CustomerMenu::printOptions() const {
    cout << "1. Browse shops / add to cart\n"
         << "2. View cart / place order\n"
         << "3. My orders\n"
         << "0. Logout\n";
}

int CustomerMenu::getOptionCount() const { return 3; }

void CustomerMenu::handleChoice(int choice) {
    switch (choice) {
        case 1: browseShop();   break;
        case 2: manageCart();   break;
        case 3: showMyOrders(); break;
        default: break;
    }
}

bool CustomerMenu::listShops() const {
    const vector<Shop>& shops = shopService.getAllShops();
    if (shops.empty()) {
        cout << "No shops yet.\n";
        return false;
    }
    for (const Shop& shop : shops) {
        cout << "[" << shop.getId() << "] " << shop.getName() << " - Rating: ";
        if (shop.getRatingCount() == 0)
            cout << "no ratings yet\n";
        else
            cout << shop.getAverageRating() << " (" << shop.getRatingCount() << " ratings)\n";
    }
    return true;
}

void CustomerMenu::browseShop() {
    // Mağaza listesi -> mağaza seçimi -> ürün ekleme. Ürün ekranında 0 girilince
    // mağaza listesine, mağaza listesinde 0 girilince ana menüye dönülür.
    while (true) {
        cout << "\n--- Shops ---\n";
        if (!listShops())
            return;

        // Geçerli bir mağaza seçilene kadar tekrar sorulur
        int shopId;
        const Shop* shop;
        while (true) {
            shopId = InputHelper::readInt("Shop id (0 = back): ", 0, 1000000);
            if (shopId == 0)
                return;
            shop = shopService.getShop(shopId);
            if (shop != nullptr)
                break;
            cout << "Error: Shop not found\n";
        }

        cout << "\n--- " << shop->getName() << " ---\n";
        for (const Product& product : shop->getProducts()) {
            cout << "[" << product.getId() << "] " << product.getName() << " - " << product.getPrice()
                 << " TL (stock: " << product.getStock() << ")\n";
        }

        while (true) {
            int productId = InputHelper::readInt("Product id to add (0 = back): ", 0, 1000000);
            if (productId == 0)
                break;   // mağaza listesine dön
            int quantity = InputHelper::readInt("Quantity: ", 1, 1000);

            try {
                // Tasarım kararı: sepet tek mağazaya bağlı
                if (!cart.isEmpty() && cart.getShopId() != shopId) {
                    // Ürün önce yeni, boş bir sepete eklenir: ürün / stok kontrolü geçmezse
                    // hata fırlar ve mevcut sepet hiç değişmemiş olur
                    Cart newCart;
                    cartService.addToCart(newCart, shopId, productId, quantity);
                    if (!InputHelper::readYesNo("Your cart has items from another shop. Clear the cart?"))
                        continue;
                    cart = newCart;
                } else {
                    cartService.addToCart(cart, shopId, productId, quantity);
                }
                cout << "Added to cart. Cart total: " << cart.getTotal() << " TL\n";
            } catch (const exception& e) {
                cout << "Error: " << e.what() << "\n";
            }
        }
    }
}

void CustomerMenu::printCart() const {
    if (cart.isEmpty()) {
        cout << "Your cart is empty.\n";
        return;
    }
    const Shop* shop = shopService.getShop(cart.getShopId());
    cout << "Cart (" << (shop != nullptr ? shop->getName() : "unknown shop") << "):\n";
    for (const CartItem& item : cart.getItems()) {
        cout << "  [" << item.getProductId() << "] " << item.getProductName() << " x" << item.getQuantity()
             << " = " << item.getSubtotal() << " TL\n";
    }
    cout << "Total: " << cart.getTotal() << " TL\n";
}

void CustomerMenu::manageCart() {
    while (true) {
        printCart();
        if (cart.isEmpty())
            return;

        cout << "1. Change quantity  2. Remove item  3. Clear cart  4. Place order  0. Back\n";
        int choice = InputHelper::readInt("Choice: ", 0, 4);
        if (choice == 0)
            return;

        // Hata burada yakalanır: kullanıcı ana menüye atılmaz, sepet ekranında kalır
        try {
            if (choice == 1) {
                int productId = askCartProductId();
                if (productId == 0)
                    continue;
                int quantity = InputHelper::readInt("New quantity: ", 1, 1000);
                cartService.updateQuantity(cart, productId, quantity);
            } else if (choice == 2) {
                int productId = askCartProductId();
                if (productId == 0)
                    continue;
                cartService.removeFromCart(cart, productId);
            } else if (choice == 3) {
                cart.clear();
            } else {
                if (placeOrder())
                    return;   // sipariş verilince sepet boşalır, ana menüye dönülür
                // ödemeden vazgeçildiyse sepet ekranında kalınır
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
}

int CustomerMenu::askCartProductId() {
    while (true) {
        int productId = InputHelper::readInt("Product id (0 = back): ", 0, 1000000);
        if (productId == 0)
            return 0;
        try {
            cartService.ensureInCart(cart, productId);
            return productId;
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";   // hatalıysa aynı soru tekrar sorulur
        }
    }
}

// ÇOK BİÇİMLİLİK: Seçime göre farklı alt sınıf oluşturulur ama hepsi Payment olarak tutulur
unique_ptr<Payment> CustomerMenu::choosePayment(double amount) {
    cout << "Payment method:\n"
         << "1. Cash on delivery\n"
         << "2. Credit card\n"
         << "3. Debit card\n"
         << "0. Cancel\n";
    int choice = InputHelper::readInt("Choice: ", 0, 3);
    if (choice == 0)
        return nullptr;

    if (choice == 1)
        return make_unique<CashOnDelivery>(amount);

    // Her alan girildiği anda kontrol edilir; hatalıysa yalnızca o alan tekrar sorulur
    string cardNumber = askCardNumber();
    if (cardNumber.empty())
        return nullptr;
    string expiry = askExpiry();
    if (expiry.empty())
        return nullptr;

    if (choice == 2) {
        int installments = InputHelper::readInt("Installments (1-12, 0 = cancel): ", 0, 12);
        if (installments == 0)
            return nullptr;
        return make_unique<CreditCard>(amount, cardNumber, expiry, installments);
    }
    return make_unique<DebitCard>(amount, cardNumber, expiry);
}

// Kurallar CardPayment'ta; menü yalnızca sorar ve mesajı gösterir
string CustomerMenu::askCardNumber() {
    while (true) {
        string input = InputHelper::readString("Card number (16 digits, 0 = cancel): ");
        if (input == "0")
            return "";
        string cardNumber = CardPayment::normalizeCardNumber(input);   // boşluklar silinir
        string error = CardPayment::validateCardNumber(cardNumber);
        if (error.empty())
            return cardNumber;
        cout << "Error: " << error << "\n";
    }
}

string CustomerMenu::askExpiry() {
    while (true) {
        string input = InputHelper::readString("Expiry date (MM/YY, 0 = cancel): ");
        if (input == "0")
            return "";
        string expiry = CardPayment::normalizeExpiry(input);   // "1228" -> "12/28"
        string error = CardPayment::validateExpiry(expiry);
        if (error.empty())
            return expiry;
        cout << "Error: " << error << "\n";
    }
}

bool CustomerMenu::placeOrder() {
    if (cart.isEmpty())
        throw runtime_error("Cannot place an order with an empty cart");

    cout << "Amount to pay: " << cart.getTotal() << " TL\n";
    unique_ptr<Payment> payment = choosePayment(cart.getTotal());
    if (!payment) {
        cout << "Payment cancelled. Your cart is unchanged.\n";
        return false;
    }
    int orderId = orderService.placeOrder(customerId, cart, std::move(payment));
    cout << "Order #" << orderId << " has been placed. Thank you!\n";
    return true;
}

void CustomerMenu::showMyOrders() {
    // Her turda liste yeniden alınır: puan verildikten sonra güncel hali görünür
    while (true) {
        vector<const Order*> orders = orderService.getCustomerOrders(customerId);
        if (orders.empty()) {
            cout << "You have no orders yet.\n";
            return;
        }
        for (const Order* order : orders)
            printCustomerOrder(*order);

        // "Rate an order" yalnızca puanlanabilir sipariş varsa gösterilir
        vector<const Order*> rateableOrders = ratingService.getRateableOrders(customerId);
        bool canRate = !rateableOrders.empty();
        cout << "\n";
        if (canRate)
            cout << "1. Rate an order\n";
        cout << "0. Back\n";

        int choice = InputHelper::readInt("Choice: ", 0, canRate ? 1 : 0);
        if (choice == 0)
            return;

        // Hata olursa ana menüye atılmaz, sipariş ekranında kalınır
        try {
            rateOrder(rateableOrders);
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
}

void CustomerMenu::printCustomerOrder(const Order& order) const {
    const Shop* shop = shopService.getShop(order.getShopId());
    cout << "\nShop: " << (shop != nullptr ? shop->getName() : "(deleted shop)");
    if (order.isDelivered())
        cout << (order.isRated() ? " | rated" : " | not rated yet");
    cout << "\n";
    printOrder(order);
}

void CustomerMenu::rateOrder(const vector<const Order*>& rateableOrders) {
    // Siparişler zaten listelendi; burada yalnızca puanlanabilir numaralar gösterilir
    printOrderIds("Rateable orders: ", rateableOrders);

    // Sipariş numarası girildiği anda kontrol edilir; geçersizse tekrar sorulur
    int orderId;
    while (true) {
        orderId = InputHelper::readInt("Order id to rate (0 = back): ", 0, 1000000);
        if (orderId == 0)
            return;
        try {
            ratingService.ensureCanRate(customerId, orderId);
            break;
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }

    int score = InputHelper::readInt("Score (1-5): ", 1, 5);
    ratingService.rateOrder(customerId, orderId, score);
    cout << "Thank you for your rating!\n";
}
