#include "services/Bank.h"

#include <stdexcept>

using namespace std;

Admin* Bank::authenticateAdmin(const string& /*u*/, const string& /*p*/) {
    throw logic_error("TODO (ATM-21 / FR11): Bank::authenticateAdmin() is not implemented.");
}

Customer* Bank::createCustomer(const string& /*name*/,
                               const string& /*initialPin*/,
                               double /*initialBalance*/,
                               const string& /*accNo*/,
                               const string& /*cardNo*/) {
    throw logic_error("TODO (ATM-22 / FR12): Bank::createCustomer() is not implemented.");
}

Account* Bank::findAccount(const string& /*accNo*/) {
    throw logic_error("TODO (ATM-22, ATM-26 / FR06, FR19): Bank::findAccount() is not implemented.");
}

Account* Bank::findAccountByCard(const string& /*cardNo*/) {
    throw logic_error("TODO (ATM-21, ATM-25): Bank::findAccountByCard() is not implemented.");
}

Card* Bank::findCard(const string& /*cardNo*/) {
    throw logic_error("TODO (ATM-21, ATM-22 / FR01, FR13): Bank::findCard() is not implemented.");
}

bool Bank::deposit(const string& /*accNo*/, double /*amount*/) {
    throw logic_error("TODO (ATM-24 / FR05, FR17): Bank::deposit() is not implemented.");
}

bool Bank::withdraw(const string& /*accNo*/, double /*amount*/) {
    throw logic_error("TODO (ATM-25 / FR04, FR17): Bank::withdraw() is not implemented.");
}

bool Bank::transfer(const string& /*from*/, const string& /*to*/, double /*amount*/) {
    throw logic_error("TODO (ATM-26 / FR06, FR17): Bank::transfer() is not implemented.");
}

void Bank::setCardBlocked(const string& /*cardNo*/, bool /*state*/) {
    throw logic_error("TODO (ATM-22 / FR13): Bank::setCardBlocked() is not implemented.");
}

vector<Transaction> Bank::getMiniStatement(const string& /*accNo*/) const {
    throw logic_error("TODO (ATM-27 / FR08): Bank::getMiniStatement() is not implemented.");
}

vector<Transaction> Bank::getAllTransactions() const {
    throw logic_error("TODO (ATM-27 / FR15): Bank::getAllTransactions() is not implemented.");
}
