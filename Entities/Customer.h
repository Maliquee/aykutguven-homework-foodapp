#ifndef PDKPROJECT_CUSTOMER_H
#define PDKPROJECT_CUSTOMER_H

#include "User.h"

class Customer : public User {
private:
    std::string address;

public:
    Customer(int id, const std::string& name, const std::string& email,
             const std::string& password, const std::string& address);

    std::string getAddress() const;

    std::string getRole() const override;
    std::string getDetails() const override;
    std::string toFileString() const override;
};

#endif //PDKPROJECT_CUSTOMER_H
