#ifndef TRACKINGSERVICE_H
#define TRACKINGSERVICE_H

#include <vector>
#include <string>
#include "models/Borrower.h"
#include "models/Book.h"
#include "utils/Date.h"

struct OverdueDetail {
    std::string borrowerName;
    std::string borrowerPhone;
    std::string bookId;
    std::string bookTitle;
    Date dueDate;
    int daysOverdue;
};

class TrackingService {
public:
    static std::vector<BorrowInfo> getBorrowingList(const std::vector<Borrower> &borrowers);
    static std::vector<BorrowInfo> getOverdueList(const std::vector<Borrower> &borrowers, const Date &today);
    static std::vector<OverdueDetail> getOverdueDetails(const std::vector<Borrower> &borrowers,
                                                         const std::vector<Book> &books,
                                                         const Date &today);
};

#endif