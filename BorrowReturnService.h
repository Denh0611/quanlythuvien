#ifndef BORROW_RETURN_SERVICE_H
#define BORROW_RETURN_SERVICE_H

#include <string>
using namespace std;

class LibraryManeger;

class BorrowReturnService {
public:
    explicit BorrowReturnService(LibraryManager& manager);

    bool borrowBook(const std::string& bookId, const std::string& borrowerId, std::string& outMessage);
    bool returnBook(const std::string& bookId, const std::string& borrowerId, double& outFine, std::string& outMessage);
private:
    LibraryManager& m_manager;
    Book* findBook(const string& bookId);
    Borrower* findBorrower(const string& borrowerId);
};

#endif 
