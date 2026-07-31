#include "models/Borrower.h"

// Constructor mặc định
Borrower::Borrower() : name(""), email(""), phone(""), address("") {}

// Constructor khởi tạo (đã bỏ id, bổ sung address)
Borrower::Borrower(std::string name, std::string email, std::string phone, std::string address)
    : name(name), email(email), phone(phone), address(address) {}

// Đếm số sách người này đang mượn (chưa trả)
int Borrower::getBorrowingCount() const {
    int count = 0;
    for (const auto& info : borrowingHistory) {
        if (!info.isReturned()) {
            count++;
        }
    }
    return count;
}

// Kiểm tra điều kiện mượn (tối đa 3 cuốn)
bool Borrower::canBorrow() const {
    return getBorrowingCount() < 3; 
}

// Thêm thông tin mượn sách
void Borrower::addBorrow(const std::string& bookId, const Date& borrowDate, const Date& dueDate) {
    BorrowInfo info(bookId, borrowDate, dueDate);
    borrowingHistory.push_back(info);
}

// Cập nhật ngày trả sách
bool Borrower::returnBorrow(const std::string& bookId, const std::string& returnDate) {
    for (auto& info : borrowingHistory) {
        if (info.bookId == bookId && !info.isReturned()) {
            info.returnDateStr = returnDate;
            return true; 
        }
    }
    return false; 
}