#include "services/ATM.h"

#include "models/Transaction.h"
#include "services/Bank.h"
#include <stdexcept>

using namespace std;

ATM::ATM(Bank& bank, double initialCash)
    : availableCash(initialCash), bank(bank) {}

bool ATM::login(const string& /*cardNo*/, const string& /*pin*/) {
    throw logic_error("TODO (ATM-21 / FR01, FR02): ATM::login() is not implemented.");
}

void ATM::logout() {
    throw logic_error("TODO (ATM-21 / FR10): ATM::logout() is not implemented.");
}

const string& ATM::getCurrentCardNo() const {
    return currentCardNo;
}

bool ATM::withdraw(double /*amount*/) {
    throw logic_error("TODO (ATM-25 / FR04, FR17): ATM::withdraw() is not implemented.");
}

void ATM::refill(double /*amount*/) {
    throw logic_error("TODO (ATM-25 / FR14): ATM::refill() is not implemented.");
}

double ATM::getCash() const {
    return availableCash;
}

void ATM::printReceipt(const Transaction& /*t*/) const {
    throw logic_error("TODO (ATM-23 / FR09): ATM::printReceipt() is not implemented.");
}
