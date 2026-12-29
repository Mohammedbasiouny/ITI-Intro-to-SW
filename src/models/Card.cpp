#include "models/Card.h"

#include <stdexcept>

using namespace std;

Card::Card(const string& cardNumber,
           const string& pin,
           int failedAttempts,
           bool blocked)
    : cardNumber(cardNumber),
      pin(pin),
      failedAttempts(failedAttempts),
      blocked(blocked) {}

const string& Card::getCardNumber() const {
    return cardNumber;
}

bool Card::verifyPin(const string& /*pin*/) {
    throw logic_error("TODO (FR01, FR02 / UC01, UC16): Card::verifyPin() is not implemented.");
}

bool Card::changePin(const string& /*oldPin*/, const string& /*newPin*/) {
    throw logic_error("TODO (FR07 / UC06): Card::changePin() is not implemented.");
}

void Card::resetFailedAttempts() {
    throw logic_error("TODO (FR01, FR13 / UC01, UC12): Card::resetFailedAttempts() is not implemented.");
}

bool Card::isBlocked() const {
    return blocked;
}

void Card::setBlocked(bool /*state*/) {
    throw logic_error("TODO (FR02, FR13 / UC12, UC16): Card::setBlocked() is not implemented.");
}
