#include <iostream>
#include "library/LibraryManager.h"
#include "services/ReportGenerator.h"
#include "utils/helper.h"

using namespace std;

void printMenu() {
    cout << "\n===== QUAN LY THU VIEN =====\n";
    cout << "1. Dang nhap\n";
    cout << "2. Xem danh sach sach\n";
    cout << "3. Tim kiem sach\n";
    cout << "4. Them sach\n";
    cout << "5. Muon sach\n";
    cout << "6. Tra sach\n";
    cout << "7. Xem danh sach dang muon\n";
    cout << "8. Xem danh sach qua han\n";
    cout << "9. Xem thong ke\n";
    cout << "10. Xuat bao cao\n";
    cout << "0. Thoat\n";
    cout << "Chon: ";
}

int main() {
    LibraryManager manager;
    manager.createSampleData();

    User* currentUser = nullptr;
    int choice;
    do {
        printMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: {
            string username, password;
            cout << "Username: "; getline(cin, username);
            cout << "Password: "; getline(cin, password);
            currentUser = manager.authenticateUser(username, password);
            if (currentUser) {
                cout << "Dang nhap thanh cong! Vai tro: " << currentUser->getRole() << endl;
            } else {
                cout << "Sai tai khoan hoac mat khau!" << endl;
            }
            break;
        }
        case 2: {
            auto books = manager.getBooks();
            cout << "\n--- DANH SACH SACH ---\n";
            for (const auto& b : books) {
                cout << b.getId() << " | " << b.getTitle() << " | " << b.getAuthor()
                     << " | Con: " << b.getAvailable() << "/" << b.getQuantity() << endl;
            }
            break;
        }
        case 3: {
            string keyword;
            cout << "Nhap tu khoa: "; getline(cin, keyword);
            auto result = manager.searchBooks(keyword);
            if (result.empty()) {
                cout << "Khong tim thay sach!" << endl;
            } else {
                for (const auto& b : result) {
                    cout << b.getId() << " | " << b.getTitle() << " | " << b.getAuthor() << endl;
                }
            }
            break;
        }
        case 4: {
            string id, title, author, category, publisher;
            int year, quantity;
            cout << "Ma sach: "; getline(cin, id);
            cout << "Ten sach: "; getline(cin, title);
            cout << "Tac gia: "; getline(cin, author);
            cout << "The loai: "; getline(cin, category);
            cout << "Nha xuat ban: "; getline(cin, publisher);
            cout << "Nam: "; cin >> year;
            cout << "So luong: "; cin >> quantity;
            cin.ignore();
            if (manager.addBook(Book(id, title, author, category, publisher, year, quantity))) {
                cout << "Them sach thanh cong!" << endl;
            } else {
                cout << "Them sach that bai (trung ma?)" << endl;
            }
            break;
        }
        case 5: {
            if (!currentUser) { cout << "Vui long dang nhap!" << endl; break; }
            string bookId, borrowerId;
            cout << "Ma sach muon: "; getline(cin, bookId);
            cout << "Ma nguoi muon: "; getline(cin, borrowerId);
            string message;
            if (manager.borrowBook(bookId, borrowerId, message)) {
                cout << message << endl;
            } else {
                cout << "Muon that bai: " << message << endl;
            }
            break;
        }
        case 6: {
            if (!currentUser) { cout << "Vui long dang nhap!" << endl; break; }
            string bookId, borrowerId;
            cout << "Ma sach tra: "; getline(cin, bookId);
            cout << "Ma nguoi muon: "; getline(cin, borrowerId);
            double fine;
            if (manager.returnBook(bookId, borrowerId, fine)) {
                cout << "Tra sach thanh cong!" << endl;
                if (fine > 0) cout << "Tien phat: " << fine << " VND" << endl;
                else cout << "Khong co tien phat." << endl;
            } else {
                cout << "Tra that bai!" << endl;
            }
            break;
        }
        case 7: {
            auto list = manager.getBorrowingList();
            cout << "\n--- SACH DANG MUON ---\n";
            if (list.empty()) cout << "Khong co sach nao dang muon.\n";
            else {
                for (const auto& info : list) {
                    cout << "Sach: " << info.bookId << " | Han tra: " << info.dueDate.toString() << endl;
                }
            }
            break;
        }
        case 8: {
            auto list = manager.getOverdueList();
            cout << "\n--- SACH QUA HAN ---\n";
            if (list.empty()) cout << "Khong co sach qua han.\n";
            else {
                for (const auto& info : list) {
                    cout << "Sach: " << info.bookId << " | Han tra: " << info.dueDate.toString() << endl;
                }
            }
            break;
        }
        case 9: {
            auto stats = manager.getStatistics();
            cout << "\n--- THONG KE ---\n";
            cout << "Tong so sach: " << stats.totalBooks << endl;
            cout << "Sach con trong kho: " << stats.totalAvailable << endl;
            cout << "Sach dang muon: " << stats.totalBorrowed << endl;
            cout << "Nguoi muon nhieu nhat: " << stats.topBorrower << endl;
            cout << "Tong tien phat: " << stats.totalFine << " VND" << endl;
            break;
        }
        case 10: {
            ReportGenerator::generateReport(manager, "report.txt");
            break;
        }
        case 0:
            cout << "Tam biet!\n";
            break;
        default:
            cout << "Chon sai!\n";
        }
    } while (choice != 0);

    return 0;
}