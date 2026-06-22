#ifndef DATAMANAGER_H
#define DATAMANAGER_H
#include "user.h"
#include <nlohmann/json.hpp>
#include <vector>
using json = nlohmann::json;

class DataManager {
private:
    DataManager();
    ~DataManager();
    static DataManager* instance;
    
    vector<Book> books;
    vector<Borrower> borrowers;
    vector<User*> users;
    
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

    vector<Book>& getBooks();
    vector<Borrower>& getBorrowers();
    vector<User*>& getUsers();

    void setBooks(vector<Book>& b);
    void setBorrowers(vector<Borrower>& b);
    void setUsers(vector<User*>& u);
};

#endif