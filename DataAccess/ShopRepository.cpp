#include "ShopRepository.h"
#include <fstream>
#include <stdexcept>
#include "FileHelper.h"
using namespace std;

ShopRepository::ShopRepository(const string& fileName) : fileName(fileName), nextId(1) {}

void ShopRepository::add(const Shop& shop) {
    shops.push_back(shop);
    if (shop.getId() >= nextId)
        nextId = shop.getId() + 1;
}

Shop* ShopRepository::findById(int id) {
    for (Shop& shop : shops) {
        if (shop.getId() == id)
            return &shop;
    }
    return nullptr;
}

bool ShopRepository::remove(int id) {
    for (size_t i = 0; i < shops.size(); i++) {
        if (shops[i].getId() == id) {
            shops.erase(shops.begin() + i);
            return true;
        }
    }
    return false;
}

const vector<Shop>& ShopRepository::getAll() const { return shops; }

int ShopRepository::getNextId() const { return nextId; }

void ShopRepository::loadFromFile() {
    shops.clear();
    nextId = 1;
    ifstream file(fileName);
    if (!file.is_open())
        return;

    string line;
    while (getline(file, line)) {
        vector<string> parts = FileHelper::split(line, '|');
        if (parts.empty())
            continue;

        if (parts[0] == "N" && parts.size() >= 2) {
            int savedNextId = stoi(parts[1]);
            if (savedNextId > nextId)
                nextId = savedNextId;
        } else if (parts[0] == "S" && parts.size() >= 6) {
            // Eski dosyalarda sıradaki ürün ID'si yoksa 1 alınır; ürünler eklenince düzelir
            int nextProductId = parts.size() >= 7 ? stoi(parts[6]) : 1;
            add(Shop(stoi(parts[1]), parts[2], stoi(parts[3]), stoi(parts[4]), stoi(parts[5]), nextProductId));
        } else if (parts[0] == "P" && parts.size() >= 5 && !shops.empty()) {
            // Ürün, kendinden önceki mağazaya aittir
            shops.back().addProduct(Product(stoi(parts[1]), parts[2], stod(parts[3]), stoi(parts[4])));
        }
    }
}

void ShopRepository::saveToFile() const {
    ofstream file(fileName);
    if (!file.is_open())
        throw runtime_error("Could not open " + fileName);
    file.precision(10);   // fiyatlar yuvarlanmadan kaydedilsin

    file << "N|" << nextId << "\n";
    for (const Shop& shop : shops) {
        file << "S|" << shop.getId() << "|" << shop.getName() << "|" << shop.getOwnerId() << "|"
             << shop.getTotalRating() << "|" << shop.getRatingCount() << "|"
             << shop.getNextProductId() << "\n";
        for (const Product& product : shop.getProducts()) {
            file << "P|" << product.getId() << "|" << product.getName() << "|"
                 << product.getPrice() << "|" << product.getStock() << "\n";
        }
    }
}
