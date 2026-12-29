#include "services/ATM.h"

#include "models/Transaction.h"
#include "services/Bank.h"

ATM::ATM(Bank& bank, double initialCash)
    : availableCash(initialCash), bank(bank) {}

bool ATM::login(const std::string& /*cardNo*/, const std::string& /*pin*/) {
    // TODO: Implement customer card login session (FR01, FR02 / UC01).
    return false;
}

void ATM::logout() {
    // TODO: Clear currentCardNo session (FR10 / UC09).
}

bool ATM::withdraw(double /*amount*/) {
    // TODO: Validate ATM cash and delegate withdrawal to Bank (FR04, FR17 / UC03).
    return false;
}

void ATM::refill(double /*amount*/) {
    // TODO: Validate positive amount and add to availableCash (FR14 / UC13).
}

double ATM::getCash() const {
    return availableCash;
}

void ATM::printReceipt(const Transaction& /*t*/) const {
    // TODO: Display transaction receipt (FR09 / UC18).
}
