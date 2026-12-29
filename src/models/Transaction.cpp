#include "models/Transaction.h"

Transaction::Transaction(int id,
                         TransactionType type,
                         double amount,
                         const std::string& dateTime,
                         const std::string& sourceAcc,
                         const std::string& targetAcc)
    : id(id),
      type(type),
      amount(amount),
      dateTime(dateTime),
      sourceAcc(sourceAcc),
      targetAcc(targetAcc) {}

int Transaction::getId() const {
    return id;
}

TransactionType Transaction::getType() const {
    return type;
}

double Transaction::getAmount() const {
    return amount;
}

const std::string& Transaction::getDateTime() const {
    return dateTime;
}

const std::string& Transaction::getSourceAcc() const {
    return sourceAcc;
}

const std::string& Transaction::getTargetAcc() const {
    return targetAcc;
}

std::string Transaction::toReceipt() const {
    // TODO: Format transaction receipt for display (FR09 / UC18).
    return "";
}
