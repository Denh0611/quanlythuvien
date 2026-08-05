#ifndef BORROW_RETURN_SERVICE_H
#define BORROW_RETURN_SERVICE_H

#include <string>
#include "utils/Date.h"

class LibraryManager;
class Book;
class Borrower;

class BorrowReturnService {
public:
    explicit BorrowReturnService(LibraryManager& manager);

    bool borrowBook(const std::string& bookId,
                    const std::string& borrowerId,
                    std::string& outMessage);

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

private:
    LibraryManager& m_manager;

    std::string dateToString(const Date& d);
    Date stringToDate(const std::string& s);
    int daysBetween(const Date& earlier, const Date& later);
    Book* findBook(const std::string& bookId);
    Borrower* findBorrower(const std::string& borrowerId);
};

#endif