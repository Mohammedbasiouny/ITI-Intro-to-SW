#include "storage/FileManager.h"

#include "services/ATM.h"
#include "services/Bank.h"
#include <stdexcept>

using namespace std;

FileManager::FileManager(const string& dataDir) : dataDir(dataDir) {}

void FileManager::load(Bank& /*bank*/, ATM& /*atm*/) {
    throw logic_error("TODO (NFR05): FileManager::load() is not implemented.");
}

void FileManager::save(const Bank& /*bank*/, const ATM& /*atm*/) {
    throw logic_error("TODO (NFR05): FileManager::save() is not implemented.");
}
