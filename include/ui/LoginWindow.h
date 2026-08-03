#pragma once

#include <QDialog>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QPropertyAnimation>
#include <QIcon>
#include "library/LibraryManager.h"
#include "models/user.h"

class LoginWindow : public QDialog
{
    Q_OBJECT

public:
    explicit LoginWindow(LibraryManager& manager, QWidget* parent = nullptr);
    ~LoginWindow();

signals:
    void loginSuccess(User* user);

protected:
    void showEvent(QShowEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private slots:
    void xuLyDangNhap();
    void doiTrangThaiMatKhau();
    void khiTenThayDoi(const QString& vanBan);
    void khiMatKhauThayDoi(const QString& vanBan);

private:
    void thietLapGiaoDien();
    QWidget* taoBangTrai();
    QWidget* taoBangPhai();
    void hienThiLoi(const QString& thongBao);
    void xoaLoi();
    QIcon taoIconTuEmoji(const QString& bieuTuong);

    LibraryManager& quanLyThuVien;
    User* nguoiDungHienTai;

    QLabel* nhanBieuTuong;
    QLabel* nhanTenUngDung;
    QLabel* nhanMoTa;
    QLabel* nhanLienHe;

    QLineEdit* oNhapTen;
    QLineEdit* oNhapMatKhau;
    QCheckBox* hopChonNho;
    QPushButton* nutDangNhap;
    QLabel* nhanLoi;
    QAction* hanhDongMatKhau;

    QPropertyAnimation* hieuUngMo;
};