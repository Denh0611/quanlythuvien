#include "services/BorrowReturnService.h"
#include "library/LibraryManager.h"
#include "models/Book.h"
#include "models/Borrower.h"
#include "services/FineCalculator.h"
#include "storage/DataManager.h"
#include "utils/Date.h"
#include <string>
#include <ctime>
using namespace std;

BorrowReturnService::BorrowReturnService(LibraryManager& manager)
    : m_manager(manager) {}

Book* BorrowReturnService::findBook(const string& bookId) {
    for (Book& b : m_manager.getBooks())
        if (b.getId() == bookId) return &b;
    return nullptr;
}

Borrower* BorrowReturnService::findBorrower(const string& borrowerId) {
    for (Borrower& br : m_manager.getBorrowers())
        if (br.getPhone() == borrowerId) return &br;
    return nullptr;
}

string BorrowReturnService::dateToString(const Date& d) {
    return d.toString();
}

Date BorrowReturnService::stringToDate(const string& s) {
    if (s.size() < 10) return Date();
    int d = stoi(s.substr(0, 2));
    int m = stoi(s.substr(3, 2));
    int y = stoi(s.substr(6, 4));
    return Date(d, m, y);
}

int BorrowReturnService::daysBetween(const Date& earlier, const Date& later) {
    return earlier.daysBetween(later);
}

static Date getToday() {
    return Date::today();
}

static Date addDaysToDate(const Date& base, int n) {
    return base.addDays(n);
}

bool BorrowReturnService::borrowBook(const string& bookId,
                                     const string& borrowerId,
                                     string& outMessage) {
    Date borrowDate = getToday();
    Date dueDate    = addDaysToDate(borrowDate, 7);
    return borrowBook(bookId, borrowerId, borrowDate, dueDate, outMessage);
}

bool BorrowReturnService::borrowBook(const string& bookId,
                                     const string& borrowerId,
                                     const Date& borrowDate,
                                     const Date& dueDate,
                                     string& outMessage) {
    Book* book = findBook(bookId);
    if (!book) {
        outMessage = "Loi: Sach voi ma '" + bookId + "' khong ton tai.";
        return false;
    }

    if (!book->isAvailable()) {
        outMessage = "Loi: Sach '" + book->getTitle() + "' hien khong con cuon nao de muon.";
        return false;
    }

    Borrower* borrower = findBorrower(borrowerId);
    if (!borrower) {
        outMessage = "Loi: Nguoi muon voi ma '" + borrowerId + "' khong ton tai.";
        return false;
    }

    if (!borrower->canBorrow()) {
        outMessage = "Loi: '" + borrower->getName()
                   + "' da muon toi da 3 cuon. Vui long tra sach truoc.";
        return false;
    }

    if (!(dueDate > borrowDate)) {
        outMessage = "Loi: Han tra phai sau ngay muon.";
        return false;
    }
    if (borrowDate.daysBetween(dueDate) > 30) {
        outMessage = "Loi: Han tra toi da khong duoc vuot qua 30 ngay.";
        return false;
    }

    book->borrowCopy();

    borrower->addBorrow(bookId, borrowDate, dueDate);

    DataManager::getInstance()->saveAllData();

    m_manager.notifyObservers();

    outMessage = "Muon sach thanh cong!\n"
                 "  Sach      : " + book->getTitle()
                                  + " (ID: " + bookId + ")\n"
                 "  Tac gia   : " + book->getAuthor() + "\n"
                 "  Nguoi muon: " + borrower->getName()
                                  + " (ID: " + borrowerId + ")\n"
                 "  Ngay muon : " + dateToString(borrowDate) + "\n"
                 "  Han tra   : " + dateToString(dueDate) + "\n"
                 "  Con lai   : " + to_string(book->getAvailable())
                                  + "/" + to_string(book->getQuantity()) + " cuon";
    return true;
}

bool BorrowReturnService::returnBook(const string& bookId,
                                     const string& borrowerId,
                                     double& outFine,
                                     string& outMessage) {
    return returnBook(bookId, borrowerId, getToday(), outFine, outMessage);
}

bool BorrowReturnService::returnBook(const string& bookId,
                                     const string& borrowerId,
                                     const Date& returnDate,
                                     double& outFine,
                                     string& outMessage) {
    outFine = 0.0;

    Borrower* borrower = findBorrower(borrowerId);
    if (!borrower) {
        outMessage = "Loi: Nguoi muon voi ma '" + borrowerId + "' khong ton tai.";
        return false;
    }

    BorrowInfo* info = nullptr;
    for (BorrowInfo& bi : borrower->getBorrowingHistoryRef()) {
        if (bi.bookId == bookId && !bi.isReturned()) {
            info = &bi;
            break;
        }
    }
    if (!info) {
        outMessage = "Loi: Khong tim thay phieu muon sach '" + bookId
                   + "' cua '" + borrower->getName() + "'. Co the da tra roi.";
        return false;
    }

    if (returnDate < info->borrowDate) {
        outMessage = "Loi: Ngay tra khong the truoc ngay muon (" + dateToString(info->borrowDate) + ").";
        return false;
    }

    string returnDateStr  = dateToString(returnDate);
    borrower->returnBorrow(bookId, returnDateStr);

    int daysOverdue = info->dueDate.daysBetween(returnDate);
    if (daysOverdue < 0) daysOverdue = 0;

    outFine    = FineCalculator::calculate(daysOverdue);
    info->fine = outFine;

    Book* book = findBook(bookId);
    if (book) book->returnCopy();

    DataManager::getInstance()->saveAllData();

    m_manager.notifyObservers();

    string dueDateStr = dateToString(info->dueDate);
    if (outFine > 0) {
        outMessage = "Tra sach thanh cong. Tra tre " + to_string(daysOverdue) + " ngay.\n"
                     "  Han tra   : " + dueDateStr + "\n"
                     "  Ngay tra  : " + returnDateStr + "\n"
                     "  Tien phat : " + to_string((long long)outFine) + " VND"
                     " (" + to_string(daysOverdue) + " ngay x "
                     + to_string((long long)FineCalculator::FINE_PER_DAY) + " VND)";
    } else {
        outMessage = "Tra sach thanh cong!\n"
                     "  Han tra   : " + dueDateStr + "\n"
                     "  Ngay tra  : " + returnDateStr + "\n"
                     "  Tien phat : Khong co (tra dung/truoc han)";
    }
    return true;
}