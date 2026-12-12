#ifndef PDKPROJECT_ADMIN_H
#define PDKPROJECT_ADMIN_H

#include "User.h"

class Admin : public User {
public:
    Admin(int id, const std::string& name, const std::string& email, const std::string& password);

    std::string getRole() const override;
};

#endif //PDKPROJECT_ADMIN_H
