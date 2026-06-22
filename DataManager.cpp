#include "DataManager.h"
#include <iostream>
using namespace std;

DataManager* DataManager::instance = nullptr;

DataManager* DataManager::getInstance() {
    if (!instance) {
        instance = new DataManager();
    }
    return instance;
}

void DataManager::loadAllData() {
    loadBooks();
    loadBorrowers();
    loadUsers();
}

void DataManager::saveAllData() {
    saveBooks();
    saveBorrowers();
    saveUsers();
}