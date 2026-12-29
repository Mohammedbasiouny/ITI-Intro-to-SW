#include "models/Customer.h"

Customer::Customer(int id, const std::string& name, const std::string& accountNumber)
    : User(id, name), accountNumber(accountNumber) {}

const std::string& Customer::getAccountNumber() const {
    return accountNumber;
}

std::string Customer::getRole() const {
    return "Customer";
}
