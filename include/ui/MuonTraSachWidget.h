#ifndef MUONTRASACHWIDGET_H
#define MUONTRASACHWIDGET_H

#include <QWidget>
#include <QStackedWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QScrollArea>
#include "library/LibraryManager.h"

class MuonTraSachWidget : public QWidget {
    Q_OBJECT

public:
    explicit MuonTraSachWidget(LibraryManager& manager, QWidget* cha = nullptr);

public slots:
    void chuyenTabMuon();
    void chuyenTabTra();

private slots:
    void xuLyMuonSach();
    void xuLyTraSach();
    void timKiemSachMuon(const QString& tuKhoa);
    void timKiemSachTra(const QString& tuKhoa);
    void chonSachTuBangMuon(int hang, int cot);
    void chonSachTuBangTra(int hang, int cot);

private:
    void thietLapGiaoDien();
    QWidget* taoTabMuon();
    QWidget* taoTabTra();

    void lamMoiBangSachMuon(const QString& tuKhoa = "");
    void lamMoiBangSachTra(const QString& tuKhoa = "");
    void hienThiThongBao(QLabel* nhan, const QString& msg, bool loi);
    void xoaThongBao(QLabel* nhan);
    void lamSachFormMuon();
    void lamSachFormTra();
    QString layNgayHomNay();

    QString styleNut(const QString& mauChinh);
    QString styleONhap();
    QString styleTable();
    QString styleTab(bool active);

    LibraryManager& quanLy;
    QPushButton* nutTabMuon;
    QPushButton* nutTabTra;
    QStackedWidget* vungNoi;

    QLineEdit* oTimSachMuon;
    QTableWidget* bangSachMuon;
    QLineEdit* oMaSachMuon;
    QLineEdit* oTenSachMuon;     
    QLineEdit* oMaNguoiMuon;
    QLineEdit* oTenNguoiMuon;    
    QPushButton* nutMuon;
    QLabel* nhanThongBaoMuon;

    QLineEdit* oTimSachTra;
    QTableWidget* bangSachTra;   
    QLineEdit* oMaPhieuTra;      
    QLineEdit* oTenSachTra;
    QLineEdit* oMaNguoiTra;
    QLineEdit* oTenNguoiTra;
    QLineEdit* oHanTra;
    QLabel* nhanTienPhat;
    QPushButton* nutTra;
    QLabel* nhanThongBaoTra;
};

#endif
