#include "services/StatisticsService.h"

int StatisticsService::getTotalBooks(const std::vector<Book> &books) {
    return books.size();
}

int StatisticsService::getTotalAvailableBooks(const std::vector<Book> &books) {
    int total = 0;
    for (const auto &book : books)
        total += book.getAvailable();
    return total;
}

int StatisticsService::getTotalBorrowedBooks(const std::vector<Book> &books) {
    // BUG CU: lay (so DAU sach) - (tong so ban con lai) -> sai logic, ra so am rat lon.
    // Dung: tong SO LUONG BAN SAO - tong so ban con lai = so ban dang duoc muon.
    int totalQuantity = 0;
    for (const auto &book : books)
        totalQuantity += book.getQuantity();
    return totalQuantity - getTotalAvailableBooks(books);
}

int StatisticsService::getActiveBorrowers(const std::vector<Borrower> &borrowers) {
    int count = 0;
    for (const auto &borrower : borrowers) {
        if (borrower.getBorrowingCount() > 0)
            count++;
    }
    return count;
}

std::string StatisticsService::getTopBorrower(const std::vector<Borrower> &borrowers) {
    std::string topName = "Chua co";
    int maxCount = 0;
    for (const auto &borrower : borrowers) {
        int count = borrower.getBorrowingHistory().size();
        if (count > maxCount) {
            maxCount = count;
            topName = borrower.getName();
        }
    }
    return topName;
}

double StatisticsService::getTotalFineCollected(const std::vector<Borrower> &borrowers) {
    double total = 0;
    for (const auto &borrower : borrowers) {
        for (const auto &info : borrower.getBorrowingHistory()) {
            if (info.isReturned()) {
                total += info.fine;
            }
        }
    }
    return total;
}