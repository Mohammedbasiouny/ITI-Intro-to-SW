#include "models/Transaction.h"

#include <stdexcept>

using namespace std;

Transaction::Transaction(int id,
                         TransactionType type,
                         double amount,
                         const string& dateTime,
                         const string& sourceAcc,
                         const string& targetAcc)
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

const string& Transaction::getDateTime() const {
    return dateTime;
}

const string& Transaction::getSourceAcc() const {
    return sourceAcc;
}

const string& Transaction::getTargetAcc() const {
    return targetAcc;
}

string Transaction::toReceipt() const {
    throw logic_error("TODO (FR09 / UC18): Transaction::toReceipt() is not implemented.");
}
