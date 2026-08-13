#include "storage/DataManager.h"
#include <fstream>
#include <iostream>
#include <QCoreApplication>
#include <QDir>
#include <QStandardPaths>
#include <QFile>

using namespace std;

DataManager* DataManager::instance = nullptr;

DataManager::DataManager() {}
DataManager::~DataManager() {
    for (User* u : users) {
        delete u;
    }
    users.clear();
}

DataManager* DataManager::getInstance() {
    if (!instance) {
        instance = new DataManager();
    }
    return instance;
}

static string getAppDataRoot() {
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (path.isEmpty()) {

        path = QCoreApplication::applicationDirPath();
    }
    QDir dir(path);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    return dir.absolutePath().toStdString();
}

static void migrateOldAppDataIfNeeded(const string& newDataDir) {
    string oldDataDir = getAppDataRoot() + "/data";
    if (QDir(QString::fromStdString(oldDataDir)) == QDir(QString::fromStdString(newDataDir))) return;

    for (const char* fname : {"books.json", "borrowers.json", "users.json"}) {
        QString oldFile = QString::fromStdString(oldDataDir) + "/" + fname;
        QString newFile = QString::fromStdString(newDataDir) + "/" + fname;
        if (QFile::exists(oldFile) && !QFile::exists(newFile)) {
            QFile::copy(oldFile, newFile);
        }
    }
}

static string getDataPath(const string& filename) {
    static const string dataDir = []() {
        string root;
#ifdef PROJECT_SOURCE_DIR
        root = PROJECT_SOURCE_DIR;
#endif
        QDir dir;
        if (!root.empty() && QDir(QString::fromStdString(root)).exists()) {
            dir = QDir(QString::fromStdString(root));
        } else {

            dir = QDir(QString::fromStdString(getAppDataRoot()));
        }

        if (!dir.exists("data")) {
            dir.mkpath("data");
        }
        string result = dir.filePath("data").toStdString();

        migrateOldAppDataIfNeeded(result);

        return result;
    }();

    return dataDir + "/" + filename;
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
        if (item.contains("description") && !item["description"].is_null()) {
            b.setDescription(item["description"]);
        }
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
                if (hist.contains("depositFee") && !hist["depositFee"].is_null()) {
                    info.depositFee = hist["depositFee"];
                } else {
                    info.depositFee = 100000.0;
                }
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
    for (User* u : users) {
        delete u;
    }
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
        item["description"] = b.getDescription();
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

            if (info.returnDateStr.empty()) {
                hist["returnDate"] = nullptr;
            } else {
                hist["returnDate"] = info.returnDateStr;
            }
            hist["fine"] = info.fine;
            hist["depositFee"] = info.depositFee;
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