#ifndef ATM_SERVICES_ATM_H
#define ATM_SERVICES_ATM_H

#include <string>

class Bank;
class Transaction;

class ATM {
public:
    explicit ATM(Bank& bank, double initialCash = 0.0);

    bool login(const std::string& cardNo, const std::string& pin);
    void logout();
    const std::string& getCurrentCardNo() const;

    bool withdraw(double amount);
    void refill(double amount);
    double getCash() const;
    void printReceipt(const Transaction& t) const;

private:
    double availableCash;
    std::string currentCardNo;
    Bank& bank;
};

#endif
