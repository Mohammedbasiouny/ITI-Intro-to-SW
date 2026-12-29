#include "services/ATM.h"

#include "models/Transaction.h"
#include "services/Bank.h"
#include <stdexcept>

using namespace std;

ATM::ATM(Bank& bank, double initialCash)
    : availableCash(initialCash), bank(bank) {}

bool ATM::login(const string& /*cardNo*/, const string& /*pin*/) {
    throw logic_error("TODO (FR01, FR02 / UC01, UC16): ATM::login() is not implemented.");
}

void ATM::logout() {
    throw logic_error("TODO (FR10 / UC09): ATM::logout() is not implemented.");
}

bool ATM::withdraw(double /*amount*/) {
    throw logic_error("TODO (FR04, FR17 / UC03): ATM::withdraw() is not implemented.");
}

void ATM::refill(double /*amount*/) {
    throw logic_error("TODO (FR14 / UC13): ATM::refill() is not implemented.");
}

double ATM::getCash() const {
    return availableCash;
}

void ATM::printReceipt(const Transaction& /*t*/) const {
    throw logic_error("TODO (FR09 / UC18): ATM::printReceipt() is not implemented.");
}
