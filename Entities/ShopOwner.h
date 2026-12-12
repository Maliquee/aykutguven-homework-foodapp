#ifndef PDKPROJECT_SHOPOWNER_H
#define PDKPROJECT_SHOPOWNER_H

#include "User.h"

class ShopOwner : public User {
private:
    int shopId;

public:
    ShopOwner(int id, const std::string& name, const std::string& email,
              const std::string& password, int shopId);

    int getShopId() const;

    std::string getRole() const override;
    std::string getDetails() const override;
    std::string toFileString() const override;
};

#endif //PDKPROJECT_SHOPOWNER_H
