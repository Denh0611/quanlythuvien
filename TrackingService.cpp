#include "TrackingService.h"

// Lay danh sach chua tra
std::vector<BorrowInfo> TrackingService::getBorrowingList(const std::vector<Borrower> &borrowers)
{
    std::vector<BorrowInfo> result;
    for (const auto &borrower : borrowers)
    {
        for (const auto &info : borrower.getBorrowingHistory())
        {
            if (!info.isReturned())
            {
                result.push_back(info);
            }
        }
    }
    return result;
}

// Lay danh sach qua han
std::vector<BorrowInfo> TrackingService::getOverdueList(const std::vector<Borrower> &borrowers, const Date &today)
{
    std::vector<BorrowInfo> result;
    for (const auto &borrower : borrowers)
    {
        for (const auto &info : borrower.getBorrowingHistory())
        {
            if (!info.isReturned())
            {
                // So sanh ngay hien tai voi han tra
                bool overdue = false;
                if (today.year > info.dueDate.year)
                    overdue = true;
                else if (today.year == info.dueDate.year && today.month > info.dueDate.month)
                    overdue = true;
                else if (today.year == info.dueDate.year && today.month == info.dueDate.month && today.day > info.dueDate.day)
                    overdue = true;

                if (overdue)
                    result.push_back(info);
            }
        }
    }
    return result;
}