#include "ui/ATMSystem.h"

#include <iostream>

ATMSystem::ATMSystem(const std::string& dataDir)
    : bank(), atm(bank), files(dataDir) {}

void ATMSystem::run() {
    files.load(bank, atm);
    std::cout << "ATM Banking System foundation ready (ATM cash: "
              << atm.getCash() << " EGP).\n";
    // TODO: Implement welcome menu loop and exit persistence (NFR01, NFR09).
}

bool ATMSystem::loginCustomer(const std::string& /*cardNo*/, const std::string& /*pin*/) {
    // TODO: Implement customer login flow via atm.login() (FR01 / UC01).
    return false;
}

bool ATMSystem::loginAdmin(const std::string& /*username*/, const std::string& /*password*/) {
    // TODO: Implement admin login flow via bank.authenticateAdmin() (FR11 / UC10).
    return false;
}

void ATMSystem::customerMenu() {
    // TODO: Implement customer menu (FR03-FR10, FR16).
}

void ATMSystem::adminMenu() {
    // TODO: Implement admin menu (FR10, FR12-FR15, FR18, FR19).
}

std::string ATMSystem::readHiddenPin() {
    // TODO: Implement masked PIN/password input (NFR03).
    return "";
}

double ATMSystem::readValidAmount() {
    // TODO: Implement safe numeric amount input validation (NFR09).
    return 0.0;
}
