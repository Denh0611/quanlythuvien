#include "LibraryManager.h"
#include <iostream>
using namespace std;

LibraryManager::LibraryManager() {
    dataManager = DataManager::getInstance();
    dataManager->loadAllData();
}

LibraryManager::~LibraryManager() {
    dataManager->saveAllData();
}

User* LibraryManager::authenticateUser(string username, string password) {
    vector<User*>& users = dataManager->getUsers();
    for (User* user : users) {
        if (user->baomat(username, password)) {
            return user;
        }
    }
    return nullptr;
}