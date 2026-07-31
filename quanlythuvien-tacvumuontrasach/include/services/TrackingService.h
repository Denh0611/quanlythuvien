#ifndef TRACKINGSERVICE_H
#define TRACKINGSERVICE_H

#include <vector>
#include "models/Borrower.h"
#include "utils/Date.h"

class TrackingService {
public:
    static std::vector<BorrowInfo> getBorrowingList(const std::vector<Borrower> &borrowers);
    static std::vector<BorrowInfo> getOverdueList(const std::vector<Borrower> &borrowers, const Date &today);
};

#endif