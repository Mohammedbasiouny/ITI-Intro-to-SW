#ifndef ATM_UI_ATM_SYSTEM_H
#define ATM_UI_ATM_SYSTEM_H

#include "services/ATM.h"
#include "services/Bank.h"
#include "storage/FileManager.h"
#include <string>

class ATMSystem {
public:
    explicit ATMSystem(const std::string& dataDir = "data");

    void run();
    bool loginCustomer(const std::string& cardNo, const std::string& pin);
    bool loginAdmin(const std::string& username, const std::string& password);

private:
    void customerMenu();
    void adminMenu();
    std::string readHiddenPin();
    double readValidAmount();

    Bank bank;
    ATM atm;
    FileManager files;
};

#endif
