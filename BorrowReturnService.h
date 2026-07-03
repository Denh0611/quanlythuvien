#pragma once

#include <string>
using namespace std;

class LibraryManager;

class BorrowReturnService {
public:
    explicit BorrowReturnService(LibraryManager& manager);

    bool borrowBook(const string& bookId,
                    const string& borrowerId,
                    string& outMessage);

    bool returnBook(const string& bookId,
                    const string& borrowerId,
                    double& outFine,
                    string& outMessage);

private:
    LibraryManager& m_manager;

    string dateToString(const Date& d);

    Date stringToDate(const string& s);

    int daysBetween(const Date& earlier, const Date& later);

    Book* findBook(const string& bookId);

    Borrower* findBorrower(const string& borrowerId);
};
