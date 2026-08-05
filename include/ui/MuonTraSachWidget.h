#ifndef MUONTRASACHWIDGET_H
#define MUONTRASACHWIDGET_H

#include <QWidget>
#include <QStackedWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QDateEdit>
#include <QDate>
#include <QScrollArea>
#include "library/LibraryManager.h"
#include "patterns/Observer.h"

// Ke thua them Observer: moi khi co thao tac them/sua/xoa/muon/tra sach
// o BAT KY man hinh nao (kho khong chi tab nay), LibraryManager se goi
// notifyObservers() va update() ben duoi se tu dong lam moi bang "Con lai".
class MuonTraSachWidget : public QWidget, public Observer {
    Q_OBJECT

public:
    explicit MuonTraSachWidget(LibraryManager& manager, QWidget* cha = nullptr);
    ~MuonTraSachWidget();

    // Observer interface: duoc LibraryManager tu dong goi sau moi thay doi du lieu
    void update() override;

public slots:
    void chuyenTabMuon();
    void chuyenTabTra();

private:
    void thietLapGiaoDien();
    QWidget* taoTabMuon();
    QWidget* taoTabTra();
    QWidget* boLayoutForm(QWidget* khungForm);

    // Bảng dữ liệu
    void lamMoiBangSachMuon(const QString& tuKhoa = "");
    void timKiemDocGiaVaLoadSachTra();

    // Xuất PDF
    void xuatPhieuMuonPDF(const QString& name, const QString& phone, 
                          const QString& address, const QString& bookId, 
                          const QString& bookName, const QString& borrowDate, 
                          const QString& dueDate);

    void xuatPhieuTraPDF(const QString& name, const QString& phone, 
                         const QString& address, const QString& bookId, 
                         const QString& borrowDate, const QString& dueDate, 
                         const QString& returnDate, int soNgayTre, double tienPhat);

    // CSS Utilities
    QString styleNut(const QString& mauChinh);
    QString styleONhap();
    QString styleDateEdit();
    QString styleTable();
    QString styleScroll();

    LibraryManager& quanLy;
    QLabel* nhanTieuTrang;
    QLabel* nhanMoTaTrang;
    QStackedWidget* vungNoi;

    // Control Tab Mượn
    QLineEdit* oTimSachMuon;
    QTableWidget* bangSachMuon;
    QLineEdit* oMaSachMuon;
    QLineEdit* oTenSachMuon;
    QLineEdit* oTenNguoiMuon;
    QLineEdit* oSoDienThoaiMuon;
    QLineEdit* oDiaChiMuon;
    QDateEdit* oNgayMuon;
    QDateEdit* oHanTraMuon;
    QPushButton* nutMuon;

    // Control Tab Trả
    QLineEdit* txtHoTenTra;
    QLineEdit* txtSdtTra;
    QLineEdit* txtDiaChiTra;
    QTableWidget* bangSachDangMuon;
    QPushButton* btnTimDocGia;
    QPushButton* btnXacNhanTra;
};

#endif // MUONTRASACHWIDGET_H