#include "models/Transaction.h"

//#include <stdexcept>
#include <iomanip>
#include <sstream>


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
    ostringstream out;
    out << "----- Receipt -----\n"
        << "Transaction ID: " << id << "\n"
        << "Date: " << dateTime << "\n";

    switch (type) {
        case TransactionType::WITHDRAWAL:
            out << "Type: Withdrawal\n";
            break;
        case TransactionType::DEPOSIT:
            out << "Type: Deposit\n";
            break;
        case TransactionType::TRANSFER:
            out << "Type: Transfer\n";
            break;
    }

    out << "Account: " << sourceAcc << "\n";
    if (!targetAcc.empty()) {
        out << "To account: " << targetAcc << "\n";
    }
    out << "Amount: " << fixed << setprecision(2) << amount << " EGP\n";
    return out.str();
}
