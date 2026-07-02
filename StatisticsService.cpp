#include "StatisticsService.h"

int StatisticsService::getTotalBooks(const std::vector<Book> &books)
{
    return books.size();
}

int StatisticsService::getTotalAvailableBooks(const std::vector<Book> &books)
{
    int total = 0;
    for (const auto &book : books)
        total += book.getAvailable();
    return total;
}

int StatisticsService::getTotalBorrowedBooks(const std::vector<Book> &books)
{
    return getTotalBooks(books) - getTotalAvailableBooks(books);
}

int StatisticsService::getActiveBorrowers(const std::vector<Borrower> &borrowers)
{
    int count = 0;
    for (const auto &borrower : borrowers)
    {
        if (borrower.getBorrowingCount() > 0)
            count++;
    }
    return count;
}

// Tim nguoi muon nhieu nhat
std::string StatisticsService::getTopBorrower(const std::vector<Borrower> &borrowers)
{
    std::string topName = "Chua co";
    int maxCount = 0;
    for (const auto &borrower : borrowers)
    {
        int count = borrower.getBorrowingHistory().size(); // tinh ca da tra
        if (count > maxCount)
        {
            maxCount = count;
            topName = borrower.getName();
        }
    }
    return topName;
}

// Tinh tong tien phat da thu
double StatisticsService::getTotalFineCollected(const std::vector<Borrower> &borrowers)
{
    double total = 0;
    for (const auto &borrower : borrowers)
    {
        for (const auto &info : borrower.getBorrowingHistory())
        {
            if (info.isReturned())
            {
                total += info.fine;
            }
        }
    }
    return total;
}
