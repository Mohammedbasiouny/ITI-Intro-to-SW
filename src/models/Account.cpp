#include "models/Account.h"

Account::Account(const std::string& accountNumber,
                 double balance,
                 const Card& card,
                 double withdrawnToday,
                 const std::string& lastWithdrawDate)
    : accountNumber(accountNumber),
      balance(balance),
      card(card),
      withdrawnToday(withdrawnToday),
      lastWithdrawDate(lastWithdrawDate) {}

const std::string& Account::getAccountNumber() const {
    return accountNumber;
}

Card& Account::getCard() {
    return card;
}

const Card& Account::getCard() const {
    return card;
}

double Account::getBalance() const {
    return balance;
}

void Account::deposit(double /*amount*/) {
    // TODO: Implement deposit balance update (FR05 / FR17).
}

bool Account::debit(double /*amount*/) {
    // TODO: Implement debit validation and balance deduction (FR04, FR06, FR17).
    return false;
}

bool Account::canWithdraw(double /*amount*/) const {
    // TODO: Implement withdrawal checks: 100 EGP multiple, 8,000 EGP/day limit, balance (FR04, FR17).
    return false;
}

std::string Account::getBasicInfo() const {
    // TODO: Format basic account info without exposing PIN (FR16 / UC08).
    return "";
}
