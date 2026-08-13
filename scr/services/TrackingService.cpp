#include "services/TrackingService.h"

std::vector<BorrowInfo> TrackingService::getBorrowingList(const std::vector<Borrower> &borrowers) {
    std::vector<BorrowInfo> result;
    for (const auto &borrower : borrowers) {
        for (const auto &info : borrower.getBorrowingHistory()) {
            if (!info.isReturned()) {
                result.push_back(info);
            }
        }
    }
    return result;
}

std::vector<BorrowInfo> TrackingService::getOverdueList(const std::vector<Borrower> &borrowers, const Date &today) {
    std::vector<BorrowInfo> result;
    for (const auto &borrower : borrowers) {
        for (const auto &info : borrower.getBorrowingHistory()) {
            if (!info.isReturned()) {
                if (today > info.dueDate) {
                    result.push_back(info);
                }
            }
        }
    }
    return result;
}

std::vector<OverdueDetail> TrackingService::getOverdueDetails(const std::vector<Borrower> &borrowers,
                                                               const std::vector<Book> &books,
                                                               const Date &today) {
    std::vector<OverdueDetail> result;
    for (const auto &borrower : borrowers) {
        for (const auto &info : borrower.getBorrowingHistory()) {
            if (!info.isReturned() && today > info.dueDate) {
                OverdueDetail detail;
                detail.borrowerName = borrower.getName();
                detail.borrowerPhone = borrower.getPhone();
                detail.bookId = info.bookId;
                detail.dueDate = info.dueDate;
                detail.daysOverdue = info.dueDate.daysBetween(today);

                detail.bookTitle = info.bookId;
                for (const auto &book : books) {
                    if (book.getId() == info.bookId) {
                        detail.bookTitle = book.getTitle();
                        break;
                    }
                }
                result.push_back(detail);
            }
        }
    }
    return result;
}