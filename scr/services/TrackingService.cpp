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