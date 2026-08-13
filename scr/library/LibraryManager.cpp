#include "library/LibraryManager.h"
#include "services/BorrowReturnService.h"
#include "services/TrackingService.h"
#include "services/StatisticsService.h"
#include "models/admin.h"
#include "models/librarian.h"
#include <iostream>

using namespace std;

LibraryManager::LibraryManager() {
    dataManager = DataManager::getInstance();
    dataManager->loadAllData();
}

LibraryManager::~LibraryManager() {
    dataManager->saveAllData();
}

User* LibraryManager::authenticateUser(string username, string password) {
    vector<User*>& users = dataManager->getUsers();
    for (User* user : users) {
        if (user->authenticate(username, password)) {
            return user;
        }
    }
    return nullptr;
}

vector<Book>& LibraryManager::getBooks() {
    return dataManager->getBooks();
}

vector<Borrower>& LibraryManager::getBorrowers() {
    return dataManager->getBorrowers();
}

vector<User*>& LibraryManager::getUsers() {
    return dataManager->getUsers();
}

bool LibraryManager::addBook(Book b) {
    for (const auto& book : dataManager->getBooks()) {
        if (book.getId() == b.getId()) {
            return false;
        }
    }
    dataManager->getBooks().push_back(b);
    dataManager->saveAllData();
    notifyObservers();
    return true;
}

bool LibraryManager::removeBook(string id) {
    auto& books = dataManager->getBooks();
    for (auto it = books.begin(); it != books.end(); ++it) {
        if (it->getId() == id) {
            if (it->getAvailable() < it->getQuantity()) {
                return false;
            }
            books.erase(it);
            dataManager->saveAllData();
            notifyObservers();
            return true;
        }
    }
    return false;
}

bool LibraryManager::updateBook(string id, Book newData) {
    for (auto& book : dataManager->getBooks()) {
        if (book.getId() == id) {

            int borrowedCount = book.getQuantity() - book.getAvailable();
            if (newData.getQuantity() < borrowedCount) {
                return false;
            }

            book.setTitle(newData.getTitle());
            book.setAuthor(newData.getAuthor());
            book.setCategory(newData.getCategory());
            book.setPublisher(newData.getPublisher());
            book.setYear(newData.getYear());
            book.setDescription(newData.getDescription());

            int diff = newData.getQuantity() - book.getQuantity();
            book.setQuantity(newData.getQuantity());
            book.setAvailable(book.getAvailable() + diff);

            dataManager->saveAllData();
            notifyObservers();
            return true;
        }
    }
    return false;
}

bool LibraryManager::addBorrower(Borrower b) {
    for (const auto& bor : dataManager->getBorrowers()) {
        if (bor.getPhone() == b.getPhone()) {
            return false;
        }
    }
    dataManager->getBorrowers().push_back(b);
    dataManager->saveAllData();
    notifyObservers();
    return true;
}

bool LibraryManager::removeBorrower(string phone) {
    auto& borrowers = dataManager->getBorrowers();
    for (auto it = borrowers.begin(); it != borrowers.end(); ++it) {
        if (it->getPhone() == phone) {
            if (it->getBorrowingCount() > 0) {
                return false;
            }
            borrowers.erase(it);
            dataManager->saveAllData();
            notifyObservers();
            return true;
        }
    }
    return false;
}

bool LibraryManager::updateBorrower(string phone, Borrower newData) {
    auto& borrowers = dataManager->getBorrowers();
    if (newData.getPhone() != phone) {
        for (const auto& bor : borrowers) {
            if (bor.getPhone() == newData.getPhone()) {
                return false;
            }
        }
    }
    for (auto& bor : borrowers) {
        if (bor.getPhone() == phone) {
            bor.setName(newData.getName());
            bor.setEmail(newData.getEmail());
            bor.setPhone(newData.getPhone());
            bor.setAddress(newData.getAddress());
            dataManager->saveAllData();
            notifyObservers();
            return true;
        }
    }
    return false;
}

vector<Book> LibraryManager::searchBooks(string keyword) {
    vector<Book> result;
    if (keyword.empty()) {
        return dataManager->getBooks();
    }
    for (const auto& book : dataManager->getBooks()) {
        if (Helpers::containsNormalized(book.getTitle(), keyword) ||
            Helpers::containsNormalized(book.getAuthor(), keyword) ||
            Helpers::containsNormalized(book.getCategory(), keyword) ||
            Helpers::containsNormalized(book.getPublisher(), keyword) ||
            Helpers::containsNormalized(book.getId(), keyword) ||
            Helpers::containsNormalized(book.getDescription(), keyword)) {
            result.push_back(book);
        }
    }
    return result;
}

bool LibraryManager::borrowBook(string bookId, string borrowerId, string& message) {
    BorrowReturnService service(*this);
    return service.borrowBook(bookId, borrowerId, message);
}

bool LibraryManager::returnBook(string bookId, string borrowerId, double& fine) {
    BorrowReturnService service(*this);
    string message;
    return service.returnBook(bookId, borrowerId, fine, message);
}

bool LibraryManager::borrowBook(const string& bookId,
                                 const string& borrowerId,
                                 const Date& borrowDate,
                                 const Date& dueDate,
                                 string& outMessage) {
    BorrowReturnService service(*this);
    return service.borrowBook(bookId, borrowerId, borrowDate, dueDate, outMessage);
}

bool LibraryManager::returnBook(const string& bookId,
                                 const string& borrowerId,
                                 double& outFine,
                                 string& outMessage) {
    BorrowReturnService service(*this);
    return service.returnBook(bookId, borrowerId, outFine, outMessage);
}

bool LibraryManager::returnBook(const string& bookId,
                                 const string& borrowerId,
                                 const Date& returnDate,
                                 double& outFine,
                                 string& outMessage) {
    BorrowReturnService service(*this);
    return service.returnBook(bookId, borrowerId, returnDate, outFine, outMessage);
}

vector<BorrowInfo> LibraryManager::getBorrowingList() {
    return TrackingService::getBorrowingList(dataManager->getBorrowers());
}

vector<BorrowInfo> LibraryManager::getOverdueList() {
    Date today = Date::today();
    return TrackingService::getOverdueList(dataManager->getBorrowers(), today);
}

vector<OverdueDetail> LibraryManager::getOverdueDetails() {
    Date today = Date::today();
    return TrackingService::getOverdueDetails(dataManager->getBorrowers(), dataManager->getBooks(), today);
}

LibraryManager::Statistics LibraryManager::getStatistics() {
    Statistics stats;
    stats.totalBooks = StatisticsService::getTotalBooks(dataManager->getBooks());
    stats.totalAvailable = StatisticsService::getTotalAvailableBooks(dataManager->getBooks());
    stats.totalBorrowed = StatisticsService::getTotalBorrowedBooks(dataManager->getBooks());
    stats.activeBorrowers = StatisticsService::getActiveBorrowers(dataManager->getBorrowers());
    stats.topBorrower = StatisticsService::getTopBorrower(dataManager->getBorrowers());
    stats.totalFine = StatisticsService::getTotalFineCollected(dataManager->getBorrowers());
    return stats;
}

void LibraryManager::createSampleData() {
    if (dataManager->getBooks().empty()) {
        addBook(Book("BK-001", "C++ Programming", "Bjarne Stroustrup", "CNTT", "NXB Khoa hoc", 2023, 5));
        addBook(Book("BK-002", "Data Structures", "Mark Allen Weiss", "CNTT", "NXB Giao duc", 2022, 3));
        addBook(Book("BK-003", "Clean Code", "Robert C. Martin", "CNTT", "NXB Tre", 2021, 2));
        addBook(Book("BK-004", "The C Programming Language", "Kernighan & Ritchie", "CNTT", "NXB Khoa hoc", 2020, 4));
        addBook(Book("BK-005", "Effective C++", "Scott Meyers", "CNTT", "NXB Tre", 2021, 3));

        addBorrower(Borrower("Nguyen Van A", "a@example.com", "0123456789"));
        addBorrower(Borrower("Tran Thi B", "b@example.com", "0987654321"));
        addBorrower(Borrower("Le Van C", "c@example.com", "0369852147"));
    }

    if (dataManager->getUsers().empty()) {
        dataManager->getUsers().push_back(new Admin("admin", "123456"));
        dataManager->getUsers().push_back(new Librarian("librarian", "123456"));
        dataManager->saveAllData();
    }
}

bool LibraryManager::addUser(User* user) {
    for (User* u : dataManager->getUsers()) {
        if (u->getUsername() == user->getUsername()) {
            return false;
        }
    }
    dataManager->getUsers().push_back(user);
    dataManager->saveAllData();
    notifyObservers();
    return true;
}

bool LibraryManager::deleteUser(string username) {
    auto& users = dataManager->getUsers();
    for (auto it = users.begin(); it != users.end(); ++it) {
        if ((*it)->getUsername() == username) {
            delete *it;
            users.erase(it);
            dataManager->saveAllData();
            notifyObservers();
            return true;
        }
    }
    return false;
}

bool LibraryManager::updateUser(string username, string newPassword, string newRole) {
    auto& users = dataManager->getUsers();
    for (auto it = users.begin(); it != users.end(); ++it) {
        if ((*it)->getUsername() == username) {
            string finalPass = newPassword.empty() ? (*it)->getPassword() : newPassword;
            string finalRole = newRole.empty() ? (*it)->getRoleStr() : newRole;

            User* updatedUser = nullptr;
            if (finalRole == "admin") {
                updatedUser = new Admin(username, finalPass);
            } else {
                updatedUser = new Librarian(username, finalPass);
            }

            delete *it;
            *it = updatedUser;
            dataManager->saveAllData();
            notifyObservers();
            return true;
        }
    }
    return false;
}

vector<User*>& LibraryManager::getAllUsers() {
    return dataManager->getUsers();
}