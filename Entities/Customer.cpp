#include "Customer.h"
using namespace std;

Customer::Customer(int id, const string& name, const string& email,
                   const string& password, const string& address)
    : User(id, name, email, password), address(address) {}

string Customer::getAddress() const { return address; }

string Customer::getRole() const { return "Customer"; }

string Customer::getDetails() const { return "Address: " + address; }

// Üst sınıfın kaydına adres eklenir
string Customer::toFileString() const { return User::toFileString() + "|" + address; }
