#ifndef PDKPROJECT_USER_H
#define PDKPROJECT_USER_H

#include <string>

// SOYUTLAMA: User soyut sınıftır. Customer, ShopOwner ve Admin bundan türer (KALITIM).
// KAPSÜLLEME: Şifre private; dışarıya verilmez, yalnızca checkPassword ile kontrol edilir.
class User {
private:
    int id;
    std::string name;
    std::string email;
    std::string password;

public:
    User(int id, const std::string& name, const std::string& email, const std::string& password);
    virtual ~User() = default;   // unique_ptr<User> ile alt sınıflar doğru silinsin

    int getId() const;
    std::string getName() const;
    std::string getEmail() const;
    bool checkPassword(const std::string& input) const;

    // ÇOK BİÇİMLİLİK: her alt sınıf kendi rolünü ve ek bilgisini döndürür
    virtual std::string getRole() const = 0;
    virtual std::string getDetails() const;
    // Alt sınıfın ek alanlarını (adres, shopId) yalnızca kendisi bilir; kaydını da kendisi üretir
    virtual std::string toFileString() const;
};

#endif //PDKPROJECT_USER_H
