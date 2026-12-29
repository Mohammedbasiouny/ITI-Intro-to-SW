#include "models/Admin.h"

Admin::Admin(int id,
             const std::string& name,
             const std::string& username,
             const std::string& password)
    : User(id, name), username(username), password(password) {}

bool Admin::authenticate(const std::string& /*u*/, const std::string& /*p*/) const {
    // TODO: Implement administrator credential verification (FR11 / UC10).
    return false;
}

std::string Admin::getRole() const {
    return "Admin";
}
