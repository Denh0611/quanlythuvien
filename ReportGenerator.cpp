#include "ReportGenerator.h"
#include <fstream>
#include <iostream>
using namespace std;

void ReportGenerator::generateReport(LibraryManager &manager, string filename)
{
    ofstream file(filename);
    if (!file.is_open())
    {
        cout << "Khong the tao file!" << endl;
        return;
    }

    // Tieu de
    file << "============================\n";
    file << "     BAO CAO THU VIEN       \n";
    file << "============================\n\n";

    // Danh sach dang muon
    file << "--- SACH DANG DUOC MUON ---\n";
    auto borrowingList = manager.getBorrowingList();
    if (borrowingList.empty())
    {
        file << "Khong co sach nao dang duoc muon.\n";
    }
    else
    {
        for (auto &info : borrowingList)
        {
            file << "Ma sach: " << info.bookId
                 << " | Ma nguoi muon: " << info.borrowerId
                 << " | Han tra: " << info.dueDate.toString() << "\n";
        }
    }

    // Danh sach qua han
    file << "\n--- SACH QUA HAN ---\n";
    auto overdueList = manager.getOverdueList();
    if (overdueList.empty())
    {
        file << "Khong co sach nao qua han.\n";
    }
    else
    {
        for (auto &info : overdueList)
        {
            file << "Ma sach: " << info.bookId
                 << " | Ma nguoi muon: " << info.borrowerId
                 << " | Han tra: " << info.dueDate.toString() << "\n";
        }
    }

    // Thong ke tong hop
    file << "\n--- THONG KE TONG HOP ---\n";
    auto stats = manager.getStatistics();
    file << "Tong so sach:          " << stats.totalBooks << " cuon\n";
    file << "Sach con trong kho:    " << stats.totalAvailable << " cuon\n";
    file << "Sach dang duoc muon:   " << stats.totalBorrowed << " cuon\n";
    file << "So nguoi dang muon:    " << stats.activeBorrowers << " nguoi\n";
    file << "Nguoi muon nhieu nhat: " << stats.topBorrower << "\n";
    file << "Tong tien phat thu:    " << stats.totalFine << " VND\n";

    file << "\n============================\n";
    file.close();

    cout << "Xuat bao cao thanh cong: " << filename << endl;
}