#include "UserRepository.h"
#include <fstream>
#include <stdexcept>
#include <utility>
#include "Admin.h"
#include "Customer.h"
#include "FileHelper.h"
#include "ShopOwner.h"
using namespace std;

UserRepository::UserRepository(const string& fileName) : fileName(fileName), nextId(1) {}

void UserRepository::add(unique_ptr<User> user) {
    if (user->getId() >= nextId)
        nextId = user->getId() + 1;
    users.push_back(std::move(user));   // unique_ptr kopyalanamaz, taşınır
}

User* UserRepository::findById(int id) {
    for (const unique_ptr<User>& user : users) {
        if (user->getId() == id)
            return user.get();
    }
    return nullptr;
}

User* UserRepository::findByEmail(const string& email) {
    for (const unique_ptr<User>& user : users) {
        if (user->getEmail() == email)
            return user.get();
    }
    return nullptr;
}

bool UserRepository::remove(int id) {
    for (size_t i = 0; i < users.size(); i++) {
        if (users[i]->getId() == id) {
            users.erase(users.begin() + i);
            return true;
        }
    }
    return false;
}

const vector<unique_ptr<User>>& UserRepository::getAll() const { return users; }

int UserRepository::getNextId() const { return nextId; }

void UserRepository::loadFromFile() {
    users.clear();
    nextId = 1;
    ifstream file(fileName);
    if (!file.is_open())
        return;   // ilk çalıştırmada dosya yok, sorun değil

    string line;
    while (getline(file, line)) {
        vector<string> parts = FileHelper::split(line, '|');
        if (parts.size() >= 2 && parts[0] == "N") {
            int savedNextId = stoi(parts[1]);
            if (savedNextId > nextId)
                nextId = savedNextId;
            continue;
        }
        if (parts.size() < 5)
            continue;   // boş / bozuk satırı atla

        string role = parts[0];
        int id = stoi(parts[1]);
        // Satırdaki role göre doğru alt sınıf oluşturulur
        if (role == "Customer" && parts.size() >= 6)
            add(make_unique<Customer>(id, parts[2], parts[3], parts[4], parts[5]));
        else if (role == "ShopOwner" && parts.size() >= 6)
            add(make_unique<ShopOwner>(id, parts[2], parts[3], parts[4], stoi(parts[5])));
        else if (role == "Admin")
            add(make_unique<Admin>(id, parts[2], parts[3], parts[4]));
    }
}

void UserRepository::saveToFile() const {
    ofstream file(fileName);
    if (!file.is_open())
        throw runtime_error("Could not open " + fileName);

    file << "N|" << nextId << "\n";
    // Her kullanıcı kendi satırını üretir (sanal fonksiyon)
    for (const unique_ptr<User>& user : users)
        file << user->toFileString() << "\n";
}
