#include "models/Account.h"

#include <stdexcept>
#include <iomanip>
#include <sstream>

using namespace std;

Account::Account(const string& accountNumber,
                 double balance,
                 const Card& card,
                 double withdrawnToday,
                 const string& lastWithdrawDate)
    : accountNumber(accountNumber),
      balance(balance),
      card(card),
      withdrawnToday(withdrawnToday),
      lastWithdrawDate(lastWithdrawDate) {}

const string& Account::getAccountNumber() const {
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
    throw logic_error("TODO (FR05, FR17 / UC04): Account::deposit() is not implemented.");
}

bool Account::debit(double /*amount*/) {
    throw logic_error("TODO (FR04, FR06, FR17 / UC03, UC05): Account::debit() is not implemented.");
}

bool Account::canWithdraw(double /*amount*/) const {
    throw logic_error("TODO (FR04, FR17 / UC03, UC17): Account::canWithdraw() is not implemented.");
}

string Account::getBasicInfo() const {
    ostringstream out;

    out << "Account number: " << accountNumber << "\n"
        << "Balance: " << fixed << setprecision(2)
        << balance << " EGP\n";

    return out.str();
}
