#include "storage/DataManager.h"
#include <fstream>
#include <iostream>
#include <QCoreApplication>
#include <QDir>

using namespace std;

DataManager* DataManager::instance = nullptr;

DataManager::DataManager() {}
DataManager::~DataManager() {}

DataManager* DataManager::getInstance() {
    if (!instance) {
        instance = new DataManager();
    }
    return instance;
}

static string findProjectRoot() {
    QDir dir(QCoreApplication::applicationDirPath());
    for (int i = 0; i < 8; ++i) {
        if (dir.exists("CMakeLists.txt")) {
            return dir.absolutePath().toStdString();
        }
        if (!dir.cdUp()) break;
    }
    // Không tìm thấy CMakeLists.txt (VD: bản build đã đóng gói/deploy)
    return QCoreApplication::applicationDirPath().toStdString();
}

static string getDataPath(const string& filename) {
    static const string projectRoot = findProjectRoot();
    QDir dir(QString::fromStdString(projectRoot));
    if (!dir.exists("data")) {
        dir.mkdir("data");
    }
    return dir.filePath(QString::fromStdString("data/" + filename)).toStdString();
}

void DataManager::loadAllData() {
    loadBooks();
    loadBorrowers();
    loadUsers();
}

void DataManager::loadBooks() {
    ifstream file(getDataPath("books.json"));
    if (!file.is_open()) return;
    json j;
    file >> j;
    books.clear();
    for (auto& item : j) {
        Book b;
        b.setId(item["id"]);
        b.setTitle(item["title"]);
        b.setAuthor(item["author"]);
        b.setCategory(item["category"]);
        b.setPublisher(item["publisher"]);
        b.setYear(item["year"]);
        b.setQuantity(item["quantity"]);
        b.setAvailable(item["available"]);
        books.push_back(b);
    }
}

void DataManager::loadBorrowers() {
    ifstream file(getDataPath("borrowers.json"));
    if (!file.is_open()) return;
    json j;
    file >> j;
    borrowers.clear();
    for (auto& item : j) {
        Borrower br;
        br.setName(item["name"]);
        br.setEmail(item["email"]);
        br.setPhone(item["phone"]);
        if (item.contains("address") && !item["address"].is_null()) {
            br.setAddress(item["address"]);
        }
        if (item.contains("history") && item["history"].is_array()) {
            for (auto& hist : item["history"]) {
                BorrowInfo info;
                info.bookId = hist["bookId"];
                info.borrowDate = Date(hist["borrowDate"][0], hist["borrowDate"][1], hist["borrowDate"][2]);
                info.dueDate = Date(hist["dueDate"][0], hist["dueDate"][1], hist["dueDate"][2]);
                if (hist.contains("returnDate") && !hist["returnDate"].is_null()) {
                    info.returnDateStr = hist["returnDate"];
                } else {
                    info.returnDateStr = "";
                }
                info.fine = hist["fine"];
                br.getBorrowingHistoryRef().push_back(info);
            }
        }
        borrowers.push_back(br);
    }
}

void DataManager::loadUsers() {
    ifstream file(getDataPath("users.json"));
    if (!file.is_open()) return;
    json j;
    file >> j;
    users.clear();
    for (auto& item : j) {
        string role = item["role"];
        User* u = nullptr;
        if (role == "admin") {
            u = new Admin(item["username"], item["password"]);
        } else if (role == "librarian") {
            u = new Librarian(item["username"], item["password"]);
        }
        if (u) users.push_back(u);
    }
}

void DataManager::saveAllData() {
    saveBooks();
    saveBorrowers();
    saveUsers();
}

void DataManager::saveBooks() {
    json j = json::array();
    for (const auto& b : books) {
        json item;
        item["id"] = b.getId();
        item["title"] = b.getTitle();
        item["author"] = b.getAuthor();
        item["category"] = b.getCategory();
        item["publisher"] = b.getPublisher();
        item["year"] = b.getYear();
        item["quantity"] = b.getQuantity();
        item["available"] = b.getAvailable();
        j.push_back(item);
    }
    ofstream file(getDataPath("books.json"));
    if (file.is_open()) {
        file << j.dump(4);
    }
}

void DataManager::saveBorrowers() {
    json j = json::array();
    for (const auto& br : borrowers) {
        json item;
        item["name"] = br.getName();
        item["email"] = br.getEmail();
        item["phone"] = br.getPhone();
        item["address"] = br.getAddress();

        json history = json::array();
        for (const auto& info : br.getBorrowingHistory()) {
            json hist;
            hist["bookId"] = info.bookId;
            hist["borrowDate"] = {info.borrowDate.getDay(), info.borrowDate.getMonth(), info.borrowDate.getYear()};
            hist["dueDate"] = {info.dueDate.getDay(), info.dueDate.getMonth(), info.dueDate.getYear()};
            hist["returnDate"] = info.returnDateStr.empty() ? nullptr : info.returnDateStr;
            hist["fine"] = info.fine;
            history.push_back(hist);
        }
        item["history"] = history;
        j.push_back(item);
    }
    ofstream file(getDataPath("borrowers.json"));
    if (file.is_open()) {
        file << j.dump(4);
    }
}

void DataManager::saveUsers() {
    json j = json::array();
    for (const auto& u : users) {
        json item;
        item["username"] = u->getUsername();
        item["password"] = u->getPassword();
        item["role"] = u->getRoleStr();
        j.push_back(item);
    }
    ofstream file(getDataPath("users.json"));
    if (file.is_open()) {
        file << j.dump(4);
    }
}

vector<Book>& DataManager::getBooks() { return books; }
vector<Borrower>& DataManager::getBorrowers() { return borrowers; }
vector<User*>& DataManager::getUsers() { return users; }

void DataManager::setBooks(vector<Book>& b) { books = b; }
void DataManager::setBorrowers(vector<Borrower>& b) { borrowers = b; }
void DataManager::setUsers(vector<User*>& u) { users = u; }