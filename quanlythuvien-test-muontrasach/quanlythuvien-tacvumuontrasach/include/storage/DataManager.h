#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <vector>
#include <string>
#include "models/Book.h"
#include "models/Borrower.h"
#include "models/user.h"
#include "models/admin.h"
#include "models/librarian.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class DataManager {
private:
    DataManager();
    ~DataManager();
    static DataManager* instance;
    
    std::vector<Book> books;
    std::vector<Borrower> borrowers;
    std::vector<User*> users;
    
    void loadBooks();
    void loadBorrowers();
    void loadUsers();
    void saveBooks();
    void saveBorrowers();
    void saveUsers();
    
public:
    static DataManager* getInstance();
    void loadAllData();
    void saveAllData();

    std::vector<Book>& getBooks();
    std::vector<Borrower>& getBorrowers();
    std::vector<User*>& getUsers();

    void setBooks(std::vector<Book>& b);
    void setBorrowers(std::vector<Borrower>& b);
    void setUsers(std::vector<User*>& u);
};

#endif