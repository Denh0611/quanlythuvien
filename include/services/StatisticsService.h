#ifndef STATISTICSSERVICE_H
#define STATISTICSSERVICE_H

#include <vector>
#include <string>
#include "models/Book.h"
#include "models/Borrower.h"

class StatisticsService {
public:
    static int getTotalBooks(const std::vector<Book> &books);
    static int getTotalAvailableBooks(const std::vector<Book> &books);
    static int getTotalBorrowedBooks(const std::vector<Book> &books);
    static int getActiveBorrowers(const std::vector<Borrower> &borrowers);
    static std::string getTopBorrower(const std::vector<Borrower> &borrowers);
    static double getTotalFineCollected(const std::vector<Borrower> &borrowers);
};

#endif