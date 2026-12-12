#include "AuthService.h"
#include <cctype>
#include <memory>
#include <stdexcept>
#include "Admin.h"
#include "Customer.h"
#include "ShopOwner.h"
using namespace std;

AuthService::AuthService(UserRepository& userRepository) : userRepository(userRepository) {}

string AuthService::normalizeEmail(const string& email) {
    string result = email;
    for (char& c : result)
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return result;
}

void AuthService::validateNewUser(const string& email, const string& password) {
    if (email.find('@') == string::npos || email.find('.') == string::npos)
        throw invalid_argument("Invalid email address");
    if (password.length() < 4)
        throw invalid_argument("Password must be at least 4 characters");
    if (userRepository.findByEmail(email) != nullptr)
        throw runtime_error("This email is already registered");
}

const User* AuthService::login(const string& email, const string& password) {
    User* user = userRepository.findByEmail(normalizeEmail(email));
    if (user == nullptr || !user->checkPassword(password))
        throw runtime_error("Invalid email or password");
    return user;
}

int AuthService::registerCustomer(const string& name, const string& email,
                                  const string& password, const string& address) {
    string lowerEmail = normalizeEmail(email);
    validateNewUser(lowerEmail, password);
    int id = userRepository.getNextId();
    userRepository.add(make_unique<Customer>(id, name, lowerEmail, password, address));
    userRepository.saveToFile();
    return id;
}

int AuthService::registerShopOwner(const string& name, const string& email,
                                   const string& password, int shopId) {
    string lowerEmail = normalizeEmail(email);
    validateNewUser(lowerEmail, password);
    int id = userRepository.getNextId();
    userRepository.add(make_unique<ShopOwner>(id, name, lowerEmail, password, shopId));
    userRepository.saveToFile();
    return id;
}

int AuthService::registerAdmin(const string& name, const string& email, const string& password) {
    string lowerEmail = normalizeEmail(email);
    validateNewUser(lowerEmail, password);
    int id = userRepository.getNextId();
    userRepository.add(make_unique<Admin>(id, name, lowerEmail, password));
    userRepository.saveToFile();
    return id;
}

void AuthService::deleteUser(int userId) {
    if (!userRepository.remove(userId))
        throw runtime_error("User not found");
    userRepository.saveToFile();
}

const User* AuthService::getUserById(int userId) {
    return userRepository.findById(userId);
}

vector<const User*> AuthService::getAllUsers() const {
    vector<const User*> result;
    for (const unique_ptr<User>& user : userRepository.getAll())
        result.push_back(user.get());
    return result;
}
