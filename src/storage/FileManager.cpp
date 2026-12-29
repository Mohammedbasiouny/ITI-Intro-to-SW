#include "storage/FileManager.h"

#include "services/ATM.h"
#include "services/Bank.h"

FileManager::FileManager(const std::string& dataDir) : dataDir(dataDir) {}

void FileManager::load(Bank& /*bank*/, ATM& /*atm*/) {
    // TODO: Load persisted CSV state from dataDir into bank and atm (NFR05).
}

void FileManager::save(const Bank& /*bank*/, const ATM& /*atm*/) {
    // TODO: Save bank and atm state to CSV files under dataDir (NFR05).
}
