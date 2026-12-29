#include "models/Customer.h"

using namespace std;

Customer::Customer(int id, const string& name, const string& accountNumber)
    : User(id, name), accountNumber(accountNumber) {}

const string& Customer::getAccountNumber() const {
    return accountNumber;
}

string Customer::getRole() const {
    return "Customer";
}
