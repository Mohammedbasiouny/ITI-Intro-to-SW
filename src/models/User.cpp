#include "models/User.h"

using namespace std;

User::User(int id, const string& name) : id(id), name(name) {}

const string& User::getName() const {
    return name;
}
