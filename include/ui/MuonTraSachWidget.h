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

class MuonTraSachWidget : public QWidget, public Observer {
    Q_OBJECT

public:
    explicit MuonTraSachWidget(LibraryManager& manager, QWidget* cha = nullptr);
    ~MuonTraSachWidget();

    void update() override;

public slots:
    void chuyenTabMuon();
    void chuyenTabTra();

private:
    void thietLapGiaoDien();
    QWidget* taoTabMuon();
    QWidget* taoTabTra();
    QWidget* boLayoutForm(QWidget* khungForm);

    void lamMoiBangSachMuon(const QString& tuKhoa = "");
    void timKiemDocGiaVaLoadSachTra();

    void xuatPhieuMuonPDF(const QString& name, const QString& phone,
                          const QString& address, const QList<QPair<QString, QString>>& listSach,
                          const QString& borrowDate, const QString& dueDate, double tongDatCoc);

    void xuatPhieuTraPDF(const QString& name, const QString& phone,
                         const QString& address, const QString& bookId,
                         const QString& bookName,
                         const QString& borrowDate, const QString& dueDate,
                         const QString& returnDate, int soNgayTre, double tienPhat);

    QString styleNut(const QString& mauChinh);
    QString styleONhap();
    QString styleDateEdit();
    QString styleTable();
    QString styleScroll();

    LibraryManager& quanLy;
    QLabel* nhanTieuTrang;
    QLabel* nhanMoTaTrang;
    QStackedWidget* vungNoi;

    QLineEdit* oTimSachMuon;
    QTableWidget* bangSachMuon;
    QPushButton* btnThemSachMuon;
    QTableWidget* bangDanhSachMuonChon;
    QPushButton* btnXoaSachMuon;
    QLabel* lblTongTienCoc;

    QLineEdit* oTenNguoiMuon;
    QLineEdit* oSoDienThoaiMuon;
    QLineEdit* oDiaChiMuon;
    QDateEdit* oNgayMuon;
    QDateEdit* oHanTraMuon;
    QPushButton* nutMuon;

    QLineEdit* txtTimDocGiaTra;
    QLineEdit* txtHoTenTra;
    QLineEdit* txtSdtTra;
    QLineEdit* txtDiaChiTra;
    QTableWidget* bangSachDangMuon;
    QPushButton* btnTimDocGia;
    QPushButton* btnXacNhanTra;
};

#endif
