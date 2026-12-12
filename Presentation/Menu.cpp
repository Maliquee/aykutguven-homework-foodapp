#include "Menu.h"
#include <exception>
#include <iostream>
#include "InputHelper.h"
using namespace std;

void Menu::run() {
    while (true) {
        cout << "\n===== " << getTitle() << " =====\n";
        printOptions();   // hangi alt sınıfın fonksiyonu çalışacağı çalışma anında belirlenir

        int choice = InputHelper::readInt("Choice: ", 0, getOptionCount());
        if (choice == 0)
            return;

        // Servislerin fırlattığı hatalar burada yakalanıp kullanıcıya gösterilir
        try {
            handleChoice(choice);
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
}

void Menu::printOrderIds(const string& label, const vector<const Order*>& orders) {
    cout << label;
    for (size_t i = 0; i < orders.size(); i++) {
        if (i > 0)
            cout << ", ";
        cout << "#" << orders[i]->getId();
    }
    cout << "\n";
}

void Menu::printOrder(const Order& order) {
    cout << "Order #" << order.getId()
         << " | Status: " << statusToString(order.getStatus())
         << " | Total: " << order.getTotal() << " TL"
         << " | Payment: " << order.getPayment().getDetails() << "\n";   // sanal fonksiyon
    for (const CartItem& item : order.getItems()) {
        cout << "    - " << item.getProductName() << " x" << item.getQuantity()
             << " = " << item.getSubtotal() << " TL\n";
    }
}
