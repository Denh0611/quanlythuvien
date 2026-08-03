#ifndef BORROWER_H
#define BORROWER_H

#include <string>
#include <vector>
#include "utils/Date.h"

// Thông tin chi tiết một lượt mượn sách
struct BorrowInfo {
    std::string bookId;        // Mã sách
    Date borrowDate;           // Ngày mượn
    Date dueDate;              // Hạn trả
    std::string returnDateStr; // Ngày thực trả
    double fine;               // Tiền phạt

    BorrowInfo() : returnDateStr(""), fine(0.0) {}
    BorrowInfo(std::string bId, Date bDate, Date dDate) 
        : bookId(bId), borrowDate(bDate), dueDate(dDate), returnDateStr(""), fine(0.0) {}

    bool isReturned() const {
        return !returnDateStr.empty();
    }
};

class Borrower {
private:
    std::string name;     // Họ và tên
    std::string email;    // Email
    std::string phone;    // Số điện thoại
    std::string address;  // Địa chỉ
    std::vector<BorrowInfo> borrowingHistory;

public:
    Borrower();
    Borrower(std::string name, std::string email, std::string phone, std::string address = "");

    bool canBorrow() const; 
    void addBorrow(const std::string& bookId, const Date& borrowDate, const Date& dueDate);
    bool returnBorrow(const std::string& bookId, const std::string& returnDate);
    int getBorrowingCount() const;

    // Getters & Setters cho Name
    std::string getName() const { return name; }
    void setName(const std::string& n) { name = n; }

    // Getters & Setters cho Email
    std::string getEmail() const { return email; }
    void setEmail(const std::string& e) { email = e; }

    // Getters & Setters cho Phone
    std::string getPhone() const { return phone; }
    void setPhone(const std::string& p) { phone = p; }

    // Getters & Setters cho Address
    std::string getAddress() const { return address; }
    void setAddress(const std::string& a) { address = a; }

    // Lịch sử mượn sách
    const std::vector<BorrowInfo>& getBorrowingHistory() const { return borrowingHistory; }
    std::vector<BorrowInfo>& getBorrowingHistoryRef() { return borrowingHistory; }
};

#endif // BORROWER_H