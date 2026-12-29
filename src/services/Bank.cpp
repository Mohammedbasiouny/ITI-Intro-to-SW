#include "services/Bank.h"

Admin* Bank::authenticateAdmin(const std::string& /*u*/, const std::string& /*p*/) {
    // TODO: Implement admin authentication (FR11 / UC10).
    return nullptr;
}

Customer* Bank::createCustomer(const std::string& /*name*/,
                               const std::string& /*initialPin*/) {
    // TODO: Implement customer, account, and card creation (FR12 / UC11).
    return nullptr;
}

Account* Bank::findAccount(const std::string& /*accNo*/) {
    // TODO: Implement account lookup by accountNumber (FR06, FR19).
    return nullptr;
}

Card* Bank::findCard(const std::string& /*cardNo*/) {
    // TODO: Implement card lookup by cardNumber (FR01, FR13).
    return nullptr;
}

bool Bank::deposit(const std::string& /*accNo*/, double /*amount*/) {
    // TODO: Implement deposit workflow and transaction recording (FR05, FR17).
    return false;
}

bool Bank::withdraw(const std::string& /*accNo*/, double /*amount*/) {
    // TODO: Implement withdrawal workflow and transaction recording (FR04, FR17).
    return false;
}

bool Bank::transfer(const std::string& /*from*/,
                    const std::string& /*to*/,
                    double /*amount*/) {
    // TODO: Implement atomic transfer workflow and transaction recording (FR06, FR17).
    return false;
}

void Bank::setCardBlocked(const std::string& /*cardNo*/, bool /*state*/) {
    // TODO: Implement card block/unblock state update (FR13 / UC12).
}

std::vector<Transaction> Bank::getMiniStatement(const std::string& /*accNo*/) const {
    // TODO: Return up to the last 5 transactions involving accNo (FR08 / UC07).
    return {};
}

std::vector<Transaction> Bank::getAllTransactions() const {
    // TODO: Return all recorded system transactions (FR15 / UC14).
    return {};
}
