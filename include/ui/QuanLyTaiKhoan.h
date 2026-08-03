#ifndef QUANLYTAIKHOAN_H
#define QUANLYTAIKHOAN_H

#include <QWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QStackedWidget>
#include "library/LibraryManager.h"

class QuanLyTaiKhoan : public QWidget {
    Q_OBJECT

public:
    explicit QuanLyTaiKhoan(LibraryManager& manager, QWidget* parent = nullptr);

private slots:
    void themTaiKhoan();
    void xoaTaiKhoan();
    void suaTaiKhoan();
    void luuSuaDoiTaiKhoan();
    void huyBoSuaDoiTaiKhoan();
    void chonHangBang(int hang, int cot);
    void lamMoiBang();

private:
    void khoiTaoGiaoDien();
    void taoViewChinh();
    void taoViewSua();
    void hienThiBangTaiKhoan();

    LibraryManager& quanLyThuVien;

    // Layout chính
    QStackedWidget* stackedWidget;
    QWidget* viewChinh;
    QWidget* viewSua;

    // Form thêm tài khoản
    QLineEdit* nhapTenDangNhap;
    QLineEdit* nhapMatKhau;
    QComboBox* chonVaiTro;
    QPushButton* nutThem;
    QLabel* nhanThongBao;

    // Bảng hiển thị tài khoản
    QTableWidget* bangTaiKhoan;
    QPushButton* nutXoa;
    QPushButton* nutSua;
    int hangHienTaiDuocChon;

    // Form sửa tài khoản
    QLineEdit* nhapTenDangNhapSua;
    QLineEdit* nhapMatKhauSua;
    QComboBox* chonVaiTroSua;
    QPushButton* nutLuuSua;
    QPushButton* nutHuyBo;
    QLabel* nhanTenTaiKhoanSua;
    QString tenTaiKhoanDangSua;
};

#endif // QUANLYTAIKHOAN_H

