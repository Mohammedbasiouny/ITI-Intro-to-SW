#ifndef ATM_MODELS_CARD_H
#define ATM_MODELS_CARD_H

#include <string>

class Card {
public:
    Card() = default;
    Card(const std::string& cardNumber,
         const std::string& pin,
         int failedAttempts = 0,
         bool blocked = false);

    const std::string& getCardNumber() const;

    bool verifyPin(const std::string& pin);
    bool changePin(const std::string& oldPin, const std::string& newPin);
    void resetFailedAttempts();
    bool isBlocked() const;
    void setBlocked(bool state);

private:
    std::string cardNumber;
    std::string pin;
    int failedAttempts = 0;
    bool blocked = false;
};

#endif
