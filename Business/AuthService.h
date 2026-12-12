#ifndef PDKPROJECT_AUTHSERVICE_H
#define PDKPROJECT_AUTHSERVICE_H

#include <string>
#include <vector>
#include "User.h"
#include "UserRepository.h"

// Kayıt, giriş ve kullanıcı işlemleri
class AuthService {
private:
    UserRepository& userRepository;

    // email ve şifre kuralları + email tekrar kontrolü
    void validateNewUser(const std::string& email, const std::string& password);

public:
    explicit AuthService(UserRepository& userRepository);

    const User* login(const std::string& email, const std::string& password);

    int registerCustomer(const std::string& name, const std::string& email,
                         const std::string& password, const std::string& address);
    int registerShopOwner(const std::string& name, const std::string& email,
                          const std::string& password, int shopId);
    int registerAdmin(const std::string& name, const std::string& email, const std::string& password);

    void deleteUser(int userId);
    const User* getUserById(int userId);
    std::vector<const User*> getAllUsers() const;
};

#endif //PDKPROJECT_AUTHSERVICE_H
