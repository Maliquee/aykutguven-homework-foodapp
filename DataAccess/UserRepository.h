#ifndef PDKPROJECT_USERREPOSITORY_H
#define PDKPROJECT_USERREPOSITORY_H

#include <memory>
#include <string>
#include <vector>
#include "IRepository.h"
#include "User.h"

// Kullanıcılar User* (unique_ptr) olarak tutulur: listede Customer, ShopOwner ve Admin
// bir arada bulunur (ÇOK BİÇİMLİLİK).
// Dosya biçimi: ilk satır N|sıradakiId, sonra her kullanıcı için Rol|id|ad|email|şifre|ek alan
class UserRepository : public IRepository<User> {
private:
    std::vector<std::unique_ptr<User>> users;
    std::string fileName;
    int nextId;   // silinen kullanıcıların ID'si tekrar kullanılmasın diye dosyada saklanır

public:
    explicit UserRepository(const std::string& fileName);

    void add(std::unique_ptr<User> user);
    User* findById(int id) override;
    User* findByEmail(const std::string& email);
    bool remove(int id) override;
    const std::vector<std::unique_ptr<User>>& getAll() const;
    int getNextId() const;

    void loadFromFile() override;
    void saveToFile() const override;
};

#endif //PDKPROJECT_USERREPOSITORY_H
