#include "models/Admin.h"

#include <stdexcept>

using namespace std;

Admin::Admin(int id,
             const string& name,
             const string& username,
             const string& password)
    : User(id, name), username(username), password(password) {}

bool Admin::authenticate(const string& /*u*/, const string& /*p*/) const {
    throw logic_error("TODO (FR11 / UC10): Admin::authenticate() is not implemented.");
}

string Admin::getRole() const {
    return "Admin";
}
