#ifndef ATM_MODELS_ADMIN_H
#define ATM_MODELS_ADMIN_H

#include "models/User.h"
#include <string>

class Admin : public User {
public:
    Admin(int id,
          const std::string& name,
          const std::string& username,
          const std::string& password);

    bool authenticate(const std::string& u, const std::string& p) const;
    std::string getRole() const override;

private:
    std::string username;
    std::string password;
};

#endif
