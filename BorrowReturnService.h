#ifndef BORROW_RETURN_SERVICE_H
#define BORROW_RETURN_SERVICE_H

#include <string>
using namespace std;

class LibraryManeger;

class BorrowReturnService {
public:
    explicit BorrowReturnService(LibraryManager& manager);

    bool borrowBook(const string& bookId, const string& borrowerId, string& outMessage);
    bool returnBook(const string& bookId, const string& borrowerId, double& outFine, string& outMessage);
private:
    LibraryManager& m_manager;
};

#endif 
