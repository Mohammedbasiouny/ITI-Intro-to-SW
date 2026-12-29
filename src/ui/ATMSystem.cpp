#include "ui/ATMSystem.h"

#include <iostream>
#include <stdexcept>

using namespace std;

ATMSystem::ATMSystem(const string& dataDir)
    : bank(), atm(bank), files(dataDir) {}

void ATMSystem::run() {
    cout << "ATM Banking System skeleton ready (ATM cash: "
         << atm.getCash() << " EGP).\n";
}

bool ATMSystem::loginCustomer(const string& /*cardNo*/, const string& /*pin*/) {
    throw logic_error("TODO (FR01 / UC01): ATMSystem::loginCustomer() is not implemented.");
}

bool ATMSystem::loginAdmin(const string& /*username*/, const string& /*password*/) {
    throw logic_error("TODO (FR11 / UC10): ATMSystem::loginAdmin() is not implemented.");
}

void ATMSystem::customerMenu() {
    throw logic_error("TODO (FR03-FR10, FR16 / NFR01): ATMSystem::customerMenu() is not implemented.");
}

void ATMSystem::adminMenu() {
    throw logic_error("TODO (FR10, FR12-FR15, FR18, FR19 / NFR01): ATMSystem::adminMenu() is not implemented.");
}

string ATMSystem::readHiddenPin() {
    throw logic_error("TODO (NFR03): ATMSystem::readHiddenPin() is not implemented.");
}

double ATMSystem::readValidAmount() {
    throw logic_error("TODO (NFR09): ATMSystem::readValidAmount() is not implemented.");
}
