#ifndef BORROWER_H
#define BORROWER_H

#include <string>
#include <vector>
#include "utils/Date.h"

struct BorrowInfo {
    std::string borrowerId;   
    std::string bookId;
    Date borrowDate;
    Date dueDate;
    std::string returnDateStr; 
    double fine;

    BorrowInfo() : returnDateStr(""), fine(0.0) {}
    BorrowInfo(std::string bId, Date bDate, Date dDate) 
        : bookId(bId), borrowDate(bDate), dueDate(dDate), returnDateStr(""), fine(0.0) {}

    bool isReturned() const {
        return !returnDateStr.empty();
    }
};

class Borrower {
private:
    std::string id;
    std::string name;
    std::string email;
    std::string phone;
    std::vector<BorrowInfo> borrowingHistory;

public:
    Borrower();
    Borrower(std::string id, std::string name, std::string email, std::string phone);

    bool canBorrow() const; 
    void addBorrow(const std::string& bookId, const Date& borrowDate, const Date& dueDate);
    bool returnBorrow(const std::string& bookId, const std::string& returnDate);
    int getBorrowingCount() const;

    std::string getId() const { return id; }
    void setId(const std::string& newId) { id = newId; }

    std::string getName() const { return name; }
    void setName(const std::string& n) { name = n; }

    std::string getEmail() const { return email; }
    void setEmail(const std::string& e) { email = e; }

    std::string getPhone() const { return phone; }
    void setPhone(const std::string& p) { phone = p; }

    const std::vector<BorrowInfo>& getBorrowingHistory() const { return borrowingHistory; }
    std::vector<BorrowInfo>& getBorrowingHistoryRef() { return borrowingHistory; }
};

#endif