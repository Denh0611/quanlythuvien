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
DataManager::~DataManager() {}

DataManager* DataManager::getInstance() {
    if (!instance) {
        instance = new DataManager();
    }
    return instance;
}

// LUU Y (lich su cac lan fix duong dan luu du lieu):
//
// 1) Ban dau: di nguoc tu thu muc chua file .exe de tim CMakeLists.txt roi
//    suy ra thu muc data/. Khi build bang Qt Creator, file .exe thuong nam
//    trong thu muc "shadow build" (vd: build-QuanLyThuVien-Desktop_Qt...-Debug),
//    la thu muc ANH EM voi thu muc ma nguon (khong phai cha/con)
//    -> khong bao gio tim thay CMakeLists.txt -> roi vao fallback: luu data/
//    ngay trong thu muc build tam thoi do. Moi lan Rebuild/Clean/doi Kit thu
//    muc build nay co the bi xoa -> mat lich su muon sach.
//
// 2) Fix truoc: chuyen sang luu o AppDataLocation (thu muc du lieu ung dung
//    chuan cua he dieu hanh, on dinh, khong bi Qt Creator xoa). Fix nay dung
//    cho van de "mat du lieu khi rebuild", NHUNG lai tao ra van de moi: du
//    lieu khong con nam trong thu muc project/data/ nua, nen khi nguoi dung
//    mo file project/data/books.json len de kiem tra thi khong thay cap nhat
//    (vi chuong trinh dang doc/ghi o mot file khac, nam o AppData).
//
// 3) Fix hien tai: dung PROJECT_SOURCE_DIR (macro duoc CMake truyen vao luc
//    compile, xem CMakeLists.txt) de biet CHINH XAC thu muc goc cua project
//    tren may, roi luon doc/ghi vao ${PROJECT_SOURCE_DIR}/data/*.json. Duong
//    dan nay:
//      - CO DINH tai thoi diem compile -> khong phu thuoc thu muc build/shadow
//        build hien tai -> Rebuild/Clean/doi Kit khong lam mat du lieu (giu
//        duoc fix cua muc 2).
//      - Chinh la file trong project ma nguoi dung mo len xem
//        (data/books.json, data/borrowers.json, data/users.json) -> them/sua/
//        xoa sach, muon/tra sach se thay cap nhat ngay trong cac file nay.
//    Neu vi ly do nao do khong build bang CMake (macro PROJECT_SOURCE_DIR
//    khong ton tai), fallback ve AppDataLocation nhu fix truoc do.
static string getAppDataRoot() {
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (path.isEmpty()) {
        // Du phong cuc doan: neu he thong khong tra ve duoc AppDataLocation,
        // dung thu muc chua file .exe (van tot hon la mot thu muc build tam thoi).
        path = QCoreApplication::applicationDirPath();
    }
    QDir dir(path);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    return dir.absolutePath().toStdString();
}

// Neu truoc day tung chay ban fix "luu o AppDataLocation", co the da co du
// lieu (sach/doc gia da them, lich su muon tra) nam o do. Ham nay copy du
// lieu do sang thu muc project/data/ (vi tri moi) DUY NHAT MOT LAN, va CHI
// khi file moi chua ton tai, de khong ghi de du lieu nguoi dung da co san
// trong project.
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
            // Fallback: khong build bang CMake (macro PROJECT_SOURCE_DIR
            // khong ton tai) -> dung lai AppDataLocation nhu truoc.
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

            // QUAN TRỌNG: không dùng toán tử ba ngôi (?:) giữa nullptr và std::string.
            // Vì std::string có constructor nhận const char*, và nullptr tự chuyển
            // sang const char*, trình biên dịch sẽ ép kiểu chung thành std::string
            // và gọi std::string(nullptr) khi nhánh rỗng -> ném std::logic_error
            // ("basic_string: construction from null is not valid") -> crash app.
            if (info.returnDateStr.empty()) {
                hist["returnDate"] = nullptr; // nlohmann::json hiểu đây là null
            } else {
                hist["returnDate"] = info.returnDateStr;
            }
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