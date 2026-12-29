#ifndef ATM_STORAGE_FILE_MANAGER_H
#define ATM_STORAGE_FILE_MANAGER_H

#include <string>

class ATM;
class Bank;

class FileManager {
public:
    explicit FileManager(const std::string& dataDir = "data");

    bool load(Bank& bank, ATM& atm);
    bool save(const Bank& bank, const ATM& atm);

private:
    std::string dataDir;
};

#endif
