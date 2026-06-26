#include "BorrowReturnService.h"
#include "FineCalculator.h"
#include "LibraryManager.h"   
#include "DataManager.h"      
#include "Book.h"          
#include "Borrower.h"     
using namespace std; 

BorrowReturnService::BorrowReturnService(LibraryManager& manager)
    : m_manager(manager) {}

Book* BorrowReturnService::findBook(const string& bookId) {
    for (Book& b : m_manager.getBooks()) {
        if (b.getId() == bookId) return &b;
    }
    return nullptr; 
}

Borrower* BorrowReturnService::findBorrower(const string& borrowerId) {
    for (Borrower& br : m_manager.getBorrowers()) {
        if (br.getId() == borrowerId) return &br;
    }
    return nullptr;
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
                   + "' da muon " + to_string(Borrower::MAX_BORROW)
                   + " cuon. Vui long tra sach truoc khi muon them.";
        return false;
    }

    book->borrowCopy();


    Date borrowDate = Date::today();
    Date dueDate    = borrowDate.addDays(7);
    borrower->addBorrow(bookId, borrowDate, dueDate);

    DataManager::getInstance()->saveAllData();

    m_manager.notifyObservers();

    outMessage = "Muon sach thanh cong!\n"
                 "  Sach      : " + book->getTitle()
                                  + " (ID: " + bookId + ")\n"
                 "  Tac gia   : " + book->getAuthor() + "\n"
                 "  Nguoi muon: " + borrower->getName()
                                  + " (ID: " + borrowerId + ")\n"
                 "  Ngay muon : " + borrowDate.toString() + "\n"
                 "  Han tra   : " + dueDate.toString() + "\n"
                 "  Con lai   : " + std::to_string(book->getAvailable())
                                  + "/" + std::to_string(book->getQuantity()) + " cuon";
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

    BorrowInfo* info = borrower->findActiveBorrow(bookId);
    if (!info) {
        outMessage = "Loi: Khong tim thay phieu muon sach '" + bookId
                   + "' cua '" + borrower->getName() + "'. Co the da tra roi.";
        return false;
    }

    Date returnDate  = Date::today();
    info->returnDate = returnDate;
    info->returned   = true;

    int daysOverdue = info->daysOverdue(returnDate);

    outFine    = FineCalculator::calculate(daysOverdue);
    info->fine = outFine;

    Book* book = findBook(bookId);
    if (book) {
        book->returnCopy();
    }

    DataManager::getInstance()->saveAllData();

    m_manager.notifyObservers();

    if (outFine > 0) {
        outMessage = "Tra sach thanh cong. Tra tre " + std::to_string(daysOverdue) + " ngay.\n"
                     "  Han tra    : " + info->dueDate.toString() + "\n"
                     "  Ngay tra   : " + returnDate.toString()    + "\n"
                     "  Tien phat  : " + std::to_string(static_cast<long long>(outFine)) + " VND"
                                       + " (" + std::to_string(daysOverdue)
                                       + " ngay x 5,000 VND)";
    } else {
        outMessage = "Tra sach thanh cong!\n"
                     "  Han tra   : " + info->dueDate.toString() + "\n"
                     "  Ngay tra  : " + returnDate.toString()    + "\n"
                     "  Tien phat : Khong co (tra dung/truoc han)";
    }
    return true;
}#include "BorrowReturnService.h"
#include "FineCalculator.h"
#include "LibraryManager.h"   
#include "DataManager.h"      
#include "Book.h"          
#include "Borrower.h"     
using namespace std; 

BorrowReturnService::BorrowReturnService(LibraryManager& manager)
    : m_manager(manager) {}

Book* BorrowReturnService::findBook(const string& bookId) {
    for (Book& b : m_manager.getBooks()) {
        if (b.getId() == bookId) return &b;
    }
    return nullptr; 
}

Borrower* BorrowReturnService::findBorrower(const string& borrowerId) {
    for (Borrower& br : m_manager.getBorrowers()) {
        if (br.getId() == borrowerId) return &br;
    }
    return nullptr;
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
                   + "' da muon " + to_string(Borrower::MAX_BORROW)
                   + " cuon. Vui long tra sach truoc khi muon them.";
        return false;
    }

    book->borrowCopy();


    Date borrowDate = Date::today();
    Date dueDate    = borrowDate.addDays(7);
    borrower->addBorrow(bookId, borrowDate, dueDate);

    DataManager::getInstance()->saveAllData();

    m_manager.notifyObservers();

    outMessage = "Muon sach thanh cong!\n"
                 "  Sach      : " + book->getTitle()
                                  + " (ID: " + bookId + ")\n"
                 "  Tac gia   : " + book->getAuthor() + "\n"
                 "  Nguoi muon: " + borrower->getName()
                                  + " (ID: " + borrowerId + ")\n"
                 "  Ngay muon : " + borrowDate.toString() + "\n"
                 "  Han tra   : " + dueDate.toString() + "\n"
                 "  Con lai   : " + std::to_string(book->getAvailable())
                                  + "/" + std::to_string(book->getQuantity()) + " cuon";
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

    BorrowInfo* info = borrower->findActiveBorrow(bookId);
    if (!info) {
        outMessage = "Loi: Khong tim thay phieu muon sach '" + bookId
                   + "' cua '" + borrower->getName() + "'. Co the da tra roi.";
        return false;
    }

    Date returnDate  = Date::today();
    info->returnDate = returnDate;
    info->returned   = true;

    int daysOverdue = info->daysOverdue(returnDate);

    outFine    = FineCalculator::calculate(daysOverdue);
    info->fine = outFine;

    Book* book = findBook(bookId);
    if (book) {
        book->returnCopy();
    }

    DataManager::getInstance()->saveAllData();

    m_manager.notifyObservers();

    if (outFine > 0) {
        outMessage = "Tra sach thanh cong. Tra tre " + std::to_string(daysOverdue) + " ngay.\n"
                     "  Han tra    : " + info->dueDate.toString() + "\n"
                     "  Ngay tra   : " + returnDate.toString()    + "\n"
                     "  Tien phat  : " + std::to_string(static_cast<long long>(outFine)) + " VND"
                                       + " (" + std::to_string(daysOverdue)
                                       + " ngay x 5,000 VND)";
    } else {
        outMessage = "Tra sach thanh cong!\n"
                     "  Han tra   : " + info->dueDate.toString() + "\n"
                     "  Ngay tra  : " + returnDate.toString()    + "\n"
                     "  Tien phat : Khong co (tra dung/truoc han)";
    }
    return true;
}
