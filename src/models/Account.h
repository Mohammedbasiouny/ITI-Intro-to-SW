#ifndef ATM_MODELS_ACCOUNT_H
#define ATM_MODELS_ACCOUNT_H

#include "models/Card.h"
#include <string>

class Account {
public:
    Account() = default;
    Account(const std::string& accountNumber,
            double balance,
            const Card& card,
            double withdrawnToday = 0.0,
            const std::string& lastWithdrawDate = "");

    const std::string& getAccountNumber() const;
    Card& getCard();
    const Card& getCard() const;

    double getBalance() const;
    void deposit(double amount);
    bool debit(double amount);
    bool canWithdraw(double amount) const;
    std::string getBasicInfo() const;

private:
    std::string accountNumber;
    double balance = 0.0;
    Card card;
    double withdrawnToday = 0.0;
    std::string lastWithdrawDate;
};

#endif
