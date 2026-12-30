#ifndef ATM_SERVICES_BANK_H
#define ATM_SERVICES_BANK_H

#include "models/Account.h"
#include "models/Admin.h"
#include "models/Customer.h"
#include "models/Transaction.h"
#include <string>
#include <vector>

class Bank {
public:
    Bank() = default;

    Admin* authenticateAdmin(const std::string& u, const std::string& p);
    Customer* createCustomer(const std::string& name,
                             const std::string& initialPin,
                             double initialBalance = 0.0,
                             const std::string& accNo = "",
                             const std::string& cardNo = "");
    Account* findAccount(const std::string& accNo);
    Account* findAccountByCard(const std::string& cardNo);
    Card* findCard(const std::string& cardNo);

    bool deposit(const std::string& accNo, double amount);
    bool withdraw(const std::string& accNo, double amount);
    bool transfer(const std::string& from, const std::string& to, double amount);
    void setCardBlocked(const std::string& cardNo, bool state);

    std::vector<Transaction> getMiniStatement(const std::string& accNo) const;
    std::vector<Transaction> getAllTransactions() const;

private:
    std::vector<Account> accounts;
    std::vector<Customer> customers;
    std::vector<Admin> admins;
    std::vector<Transaction> transactions;
};

#endif
