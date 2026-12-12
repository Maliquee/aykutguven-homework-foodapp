#include "ShopOwner.h"
using namespace std;

ShopOwner::ShopOwner(int id, const string& name, const string& email,
                     const string& password, int shopId)
    : User(id, name, email, password), shopId(shopId) {}

int ShopOwner::getShopId() const { return shopId; }

string ShopOwner::getRole() const { return "ShopOwner"; }

string ShopOwner::getDetails() const { return "Shop ID: " + to_string(shopId); }

string ShopOwner::toFileString() const { return User::toFileString() + "|" + to_string(shopId); }
