#include "models/Card.h"

Card::Card(const std::string& cardNumber,
           const std::string& pin,
           int failedAttempts,
           bool blocked)
    : cardNumber(cardNumber),
      pin(pin),
      failedAttempts(failedAttempts),
      blocked(blocked) {}

const std::string& Card::getCardNumber() const {
    return cardNumber;
}

bool Card::verifyPin(const std::string& /*pin*/) {
    // TODO: Implement PIN verification and 3-attempt blocking rule (FR01, FR02).
    return false;
}

bool Card::changePin(const std::string& /*oldPin*/, const std::string& /*newPin*/) {
    // TODO: Implement 4-digit PIN change validation (FR07 / UC06).
    return false;
}

void Card::resetFailedAttempts() {
    // TODO: Reset failedAttempts counter to 0 (UC01 / UC12).
}

bool Card::isBlocked() const {
    return blocked;
}

void Card::setBlocked(bool /*state*/) {
    // TODO: Update card blocked state (FR02 / FR13).
}
