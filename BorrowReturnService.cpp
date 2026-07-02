#include "BorrowReturnService.h"
#include "FineCalculator.h"
#include "LibraryManager.h"
#include "DataManager.h"
#include "Book.h"
#include "Borrower.h"
#include <ctime>
#include <sstream>
#include <iomanip>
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
        if (br.getId() == borrowerId) return &br;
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
    auto toTm = [](const Date& d) -> tm {
        tm t{};
        t.tm_mday  = d.day;
        t.tm_mon   = d.month - 1;
        t.tm_year  = d.year  - 1900;
        t.tm_isdst = -1;
        return t;
    };

    tm t1 = toTm(earlier);
    tm t2 = toTm(later);
    time_t time1 = mktime(&t1);
    time_t time2 = mktime(&t2);
    double diff  = difftime(time2, time1);
    return (int)(diff / 86400.0);
}

static Date getToday() {
    time_t t   = time(nullptr);
    tm*    ltm = localtime(&t);
    return Date(ltm->tm_mday, ltm->tm_mon + 1, ltm->tm_year + 1900);
}

static Date addDaysToDate(const Date& base, int n) {
    tm t{};
    t.tm_mday  = base.day;
    t.tm_mon   = base.month - 1;
    t.tm_year  = base.year  - 1900;
    t.tm_isdst = -1;
    time_t raw = mktime(&t) + (time_t)n * 86400;
    tm* lt     = localtime(&raw);
    return Date(lt->tm_mday, lt->tm_mon + 1, lt->tm_year + 1900);
}

bool BorrowReturnService::borrowBook(const string& bookId,
                                     const string& borrowerId,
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

    book->borrowCopy();

    Date borrowDate = getToday();
    Date dueDate    = addDaysToDate(borrowDate, 7);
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

    Date returnDate       = getToday();
    string returnDateStr  = dateToString(returnDate);
    borrower->returnBorrow(bookId, returnDateStr); 

    int daysOverdue = daysBetween(info->dueDate, returnDate);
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
                     " (" + to_string(daysOverdue) + " ngay x 5,000 VND)";
    } else {
        outMessage = "Tra sach thanh cong!\n"
                     "  Han tra   : " + dueDateStr + "\n"
                     "  Ngay tra  : " + returnDateStr + "\n"
                     "  Tien phat : Khong co (tra dung/truoc han)";
    }
    return true;
}
