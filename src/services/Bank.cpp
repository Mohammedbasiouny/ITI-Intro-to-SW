#include "services/Bank.h"

#include <stdexcept>

using namespace std;

Admin* Bank::authenticateAdmin(const string& /*u*/, const string& /*p*/) {
    throw logic_error("TODO (FR11 / UC10): Bank::authenticateAdmin() is not implemented.");
}

Customer* Bank::createCustomer(const string& /*name*/, const string& /*initialPin*/) {
    throw logic_error("TODO (FR12 / UC11): Bank::createCustomer() is not implemented.");
}

Account* Bank::findAccount(const string& /*accNo*/) {
    throw logic_error("TODO (FR06, FR19 / UC05, UC15): Bank::findAccount() is not implemented.");
}

Card* Bank::findCard(const string& /*cardNo*/) {
    throw logic_error("TODO (FR01, FR13 / UC01, UC12): Bank::findCard() is not implemented.");
}

bool Bank::deposit(const string& /*accNo*/, double /*amount*/) {
    throw logic_error("TODO (FR05, FR17 / UC04): Bank::deposit() is not implemented.");
}

bool Bank::withdraw(const string& /*accNo*/, double /*amount*/) {
    throw logic_error("TODO (FR04, FR17 / UC03): Bank::withdraw() is not implemented.");
}

bool Bank::transfer(const string& /*from*/, const string& /*to*/, double /*amount*/) {
    throw logic_error("TODO (FR06, FR17 / UC05): Bank::transfer() is not implemented.");
}

void Bank::setCardBlocked(const string& /*cardNo*/, bool /*state*/) {
    throw logic_error("TODO (FR13 / UC12): Bank::setCardBlocked() is not implemented.");
}

vector<Transaction> Bank::getMiniStatement(const string& /*accNo*/) const {
    throw logic_error("TODO (FR08 / UC07): Bank::getMiniStatement() is not implemented.");
}

vector<Transaction> Bank::getAllTransactions() const {
    throw logic_error("TODO (FR15 / UC14): Bank::getAllTransactions() is not implemented.");
}
