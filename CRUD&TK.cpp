#include "LibraryManager.h"
#include <algorithm>
#include <cctype>

std::string toLowerString(std::string s) {
    for (char &c : s) c = std::tolower(static_cast<unsigned char>(c));
    return s;
}

bool containsIgnoreCase(const std::string& haystack, const std::string& needle) {
    return toLowerString(haystack).find(toLowerString(needle)) != std::string::npos;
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
            book.setTitle(newData.getTitle());
            book.setAuthor(newData.getAuthor());
            book.setCategory(newData.getCategory());
            book.setPublisher(newData.getPublisher());
            book.setYear(newData.getYear());
            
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
        if (bor.getId() == b.getId()) {
            return false; 
        }
    }
    dataManager->getBorrowers().push_back(b);
    dataManager->saveAllData();
    notifyObservers();
    return true;
}

bool LibraryManager::removeBorrower(string id) {
    auto& borrowers = dataManager->getBorrowers();
    for (auto it = borrowers.begin(); it != borrowers.end(); ++it) {
        if (it->getId() == id) {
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

bool LibraryManager::updateBorrower(string id, Borrower newData) {
    for (auto& bor : dataManager->getBorrowers()) {
        if (bor.getId() == id) {
            bor.setName(newData.getName());
            bor.setEmail(newData.getEmail());
            bor.setPhone(newData.getPhone());
            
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
        if (containsIgnoreCase(book.getTitle(), keyword) || 
            containsIgnoreCase(book.getAuthor(), keyword) ||
            containsIgnoreCase(book.getCategory(), keyword)) {
            result.push_back(book);
        }
    }
    
    return result; 
}
