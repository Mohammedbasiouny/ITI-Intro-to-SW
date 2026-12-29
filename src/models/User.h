#ifndef ATM_MODELS_USER_H
#define ATM_MODELS_USER_H

#include <string>

class User {
public:
    User(int id, const std::string& name);
    virtual ~User() = default;

    const std::string& getName() const;
    virtual std::string getRole() const = 0;

protected:
    int id;
    std::string name;
};

#endif
