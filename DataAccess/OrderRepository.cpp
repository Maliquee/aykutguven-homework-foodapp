#include "OrderRepository.h"
#include <fstream>
#include <stdexcept>
#include <utility>
#include "CashOnDelivery.h"
#include "CreditCard.h"
#include "DebitCard.h"
#include "FileHelper.h"
using namespace std;

OrderRepository::OrderRepository(const string& fileName) : fileName(fileName) {}

// Order içinde unique_ptr olduğu için kopyalanamaz; vektöre taşınır (std::move)
void OrderRepository::add(Order order) {
    orders.push_back(std::move(order));
}

Order* OrderRepository::findById(int id) {
    for (Order& order : orders) {
        if (order.getId() == id)
            return &order;
    }
    return nullptr;
}

bool OrderRepository::remove(int id) {
    for (size_t i = 0; i < orders.size(); i++) {
        if (orders[i].getId() == id) {
            orders.erase(orders.begin() + i);
            return true;
        }
    }
    return false;
}

const vector<Order>& OrderRepository::getAll() const { return orders; }
vector<Order>& OrderRepository::getAll() { return orders; }

// parts[7] ödeme türü; kartlı ödemelerde arkasından son 4 hane, son kullanma, (taksit)
unique_ptr<Payment> OrderRepository::createPayment(const vector<string>& parts, double amount) {
    string type = parts[7];
    if (type == "Credit Card" && parts.size() >= 11)
        return make_unique<CreditCard>(amount, parts[8], parts[9], stoi(parts[10]));
    if (type == "Debit Card" && parts.size() >= 10)
        return make_unique<DebitCard>(amount, parts[8], parts[9]);
    return make_unique<CashOnDelivery>(amount);
}

void OrderRepository::loadFromFile() {
    orders.clear();
    ifstream file(fileName);
    if (!file.is_open())
        return;

    string line;
    while (getline(file, line)) {
        vector<string> parts = FileHelper::split(line, '|');
        if (parts.size() < 8 || parts[0] != "O")
            continue;

        int id = stoi(parts[1]);
        int customerId = stoi(parts[2]);
        int shopId = stoi(parts[3]);
        OrderStatus status = static_cast<OrderStatus>(stoi(parts[4]));
        bool rated = parts[5] == "1";
        int itemCount = stoi(parts[6]);

        // Sipariş satırının altındaki ürün satırlarını oku
        vector<CartItem> items;
        double total = 0;
        for (int i = 0; i < itemCount && getline(file, line); i++) {
            vector<string> itemParts = FileHelper::split(line, '|');
            if (itemParts.size() < 5 || itemParts[0] != "I")
                continue;
            CartItem item(stoi(itemParts[1]), itemParts[2], stod(itemParts[3]), stoi(itemParts[4]));
            total += item.getSubtotal();
            items.push_back(item);
        }

        if (items.empty())
            continue;
        add(Order(id, customerId, shopId, items, createPayment(parts, total), status, rated));
    }
}

void OrderRepository::saveToFile() const {
    ofstream file(fileName);
    if (!file.is_open())
        throw runtime_error("Could not open " + fileName);
    file.precision(10);   // fiyatlar yuvarlanmadan kaydedilsin

    for (const Order& order : orders) {
        file << "O|" << order.getId() << "|" << order.getCustomerId() << "|" << order.getShopId() << "|"
             << static_cast<int>(order.getStatus()) << "|" << (order.isRated() ? 1 : 0) << "|"
             << order.getItems().size() << "|"
             << order.getPayment().toFileString() << "\n";   // ödeme türü kendi bilgisini yazar
        for (const CartItem& item : order.getItems()) {
            file << "I|" << item.getProductId() << "|" << item.getProductName() << "|"
                 << item.getUnitPrice() << "|" << item.getQuantity() << "\n";
        }
    }
}
