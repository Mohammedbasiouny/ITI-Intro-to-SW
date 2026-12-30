#ifndef ATM_MODELS_TRANSACTION_H
#define ATM_MODELS_TRANSACTION_H

#include <string>

enum class TransactionType {
    WITHDRAWAL,
    DEPOSIT,
    TRANSFER
};

class Transaction {
public:
    Transaction(int id,
                TransactionType type,
                double amount,
                const std::string& dateTime,
                const std::string& sourceAcc,
                const std::string& targetAcc = "");

    int getId() const;
    TransactionType getType() const;
    double getAmount() const;
    const std::string& getDateTime() const;
    const std::string& getSourceAcc() const;
    const std::string& getTargetAcc() const;

    std::string toReceipt() const;

private:
    int id;
    TransactionType type;
    double amount;
    std::string dateTime;
    std::string sourceAcc;
    std::string targetAcc;
};

#endif
