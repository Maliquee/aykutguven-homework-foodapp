#include "User.h"
using namespace std;

User::User(int id, const string& name, const string& email, const string& password)
    : id(id), name(name), email(email), password(password) {}

int User::getId() const { return id; }
string User::getName() const { return name; }
string User::getEmail() const { return email; }

bool User::checkPassword(const string& input) const {
    return password == input;
}

string User::getDetails() const { return "-"; }

// Ortak alanlar: rol|id|ad|email|şifre
string User::toFileString() const {
    return getRole() + "|" + to_string(id) + "|" + name + "|" + email + "|" + password;
}
