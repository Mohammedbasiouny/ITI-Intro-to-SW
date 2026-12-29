#ifndef ATM_MODELS_CUSTOMER_H
#define ATM_MODELS_CUSTOMER_H

#include "models/User.h"
#include <string>

class Customer : public User {
public:
    Customer(int id, const std::string& name, const std::string& accountNumber);

    const std::string& getAccountNumber() const;
    std::string getRole() const override;

private:
    std::string accountNumber;
};

#endif
