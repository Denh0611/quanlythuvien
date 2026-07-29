#include "models/Borrower.h"

Borrower::Borrower() : id(""), name(""), email(""), phone("") {}

Borrower::Borrower(std::string id, std::string name, std::string email, std::string phone)
    : id(id), name(name), email(email), phone(phone) {}

int Borrower::getBorrowingCount() const {
    int count = 0;
    for (const auto& info : borrowingHistory) {
        if (!info.isReturned()) {
            count++;
        }
    }
    return count;
}

bool Borrower::canBorrow() const {
    return getBorrowingCount() < 3; 
}

void Borrower::addBorrow(const std::string& bookId, const Date& borrowDate, const Date& dueDate) {
    BorrowInfo info;
    info.bookId = bookId;
    info.borrowDate = borrowDate;
    info.dueDate = dueDate;
    info.returnDateStr = "";
    info.fine = 0.0;
    borrowingHistory.push_back(info);
}

bool Borrower::returnBorrow(const std::string& bookId, const std::string& returnDate) {
    for (auto& info : borrowingHistory) {
        if (info.bookId == bookId && !info.isReturned()) {
            info.returnDateStr = returnDate;
            return true; 
        }
    }
    return false; 
}