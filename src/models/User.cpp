#include "models/User.h"

User::User(int id, const std::string& name) : id(id), name(name) {}

const std::string& User::getName() const {
    return name;
}
