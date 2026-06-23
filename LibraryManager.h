#ifndef LIBRARYMANAGER_H
#define LIBRARYMANAGER_H
#include "Subject.h"
#include "DataManager.h"

class LibraryManager : public Subject {
private:
    DataManager* dataManager;
    
public:
    LibraryManager();
    ~LibraryManager();
    
    vector<Book>& getBooks();
    vector<Borrower>& getBorrowers();
    vector<User*>& getUsers();

    bool addBook(Book b);
    bool removeBook(string id);
    bool updateBook(string id, Book newData);

    bool addBorrower(Borrower b);
    bool removeBorrower(string id);
    bool updateBorrower(string id, Borrower newData);

    User* authenticateUser(string username, string password);

    vector<Book> searchBooks(string keyword);

    bool borrowBook(string bookId, string borrowerId, string& message);
    bool returnBook(string bookId, string borrowerId, double& fine);

    vector<BorrowInfo> getBorrowingList();
    vector<BorrowInfo> getOverdueList();

    struct Statistics {
        int totalBooks;
        int totalAvailable;
        int totalBorrowed;
        int activeBorrowers;
        string topBorrower;
        double totalFine;
    };
    Statistics getStatistics();

    void createSampleData();
};

#endif