#include "storage/FileManager.h"

#include "services/ATM.h"
#include "services/Bank.h"
#include <stdexcept>

using namespace std;

FileManager::FileManager(const string& dataDir) : dataDir(dataDir) {}

bool FileManager::load(Bank& /*bank*/, ATM& /*atm*/) {
    throw logic_error("TODO (ATM-28, ATM-29 / NFR05): FileManager::load() is not implemented.");
}

bool FileManager::save(const Bank& /*bank*/, const ATM& /*atm*/) {
    throw logic_error("TODO (ATM-28, ATM-29 / NFR04, NFR05): FileManager::save() is not implemented.");
}
