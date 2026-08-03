#ifndef LIBRARYMANAGER_H
#define LIBRARYMANAGER_H

#include <vector>
#include <string>
#include "patterns/Subject.h"
#include "storage/DataManager.h"
#include "models/Book.h"
#include "models/Borrower.h"
#include "models/user.h"
#include "utils/helper.h"

class LibraryManager : public Subject {
private:
    DataManager* dataManager;
    
public:
    LibraryManager();
    ~LibraryManager();
    
    std::vector<Book>& getBooks();
    std::vector<Borrower>& getBorrowers();
    std::vector<User*>& getUsers();

    bool addBook(Book b);
    bool removeBook(std::string id);
    bool updateBook(std::string id, Book newData);

    bool addBorrower(Borrower b);
    bool removeBorrower(std::string phone);
    bool updateBorrower(std::string phone, Borrower newData);

    User* authenticateUser(std::string username, std::string password);

    std::vector<Book> searchBooks(std::string keyword);

    bool borrowBook(std::string bookId, std::string borrowerId, std::string& message);
    bool returnBook(std::string bookId, std::string borrowerId, double& fine);

    // Overload cho phep thu thu tu chon ngay muon / han tra
    bool borrowBook(const std::string& bookId,
                    const std::string& borrowerId,
                    const Date& borrowDate,
                    const Date& dueDate,
                    std::string& outMessage);

    bool returnBook(const std::string& bookId,
                    const std::string& borrowerId,
                    double& outFine,
                    std::string& outMessage);

    // Overload cho phep thu thu tu chon ngay tra thuc te
    bool returnBook(const std::string& bookId,
                    const std::string& borrowerId,
                    const Date& returnDate,
                    double& outFine,
                    std::string& outMessage);

    std::vector<BorrowInfo> getBorrowingList();
    std::vector<BorrowInfo> getOverdueList();

    struct Statistics {
        int totalBooks;
        int totalAvailable;
        int totalBorrowed;
        int activeBorrowers;
        std::string topBorrower;
        double totalFine;
    };
    Statistics getStatistics();

    void createSampleData();

    // Thêm vào public:
    bool addUser(User* user);
    bool deleteUser(std::string username);
    bool updateUser(std::string username, std::string newPassword, std::string newRole);
    std::vector<User*>& getAllUsers();
};


#endif