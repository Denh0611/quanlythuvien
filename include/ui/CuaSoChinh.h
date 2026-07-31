#ifndef CUASOCHINHH
#define CUASOCHINHH

#include <QMainWindow>
#include <QStackedWidget>
#include "ui/BangDieuHuong.h"
#include "ui/BangDieuKhien.h"
#include "ui/ThanhTimKiem.h"
#include "ui/MuonTraSachWidget.h"
#include "models/user.h"
#include "library/LibraryManager.h"

class CuaSoChinh : public QMainWindow {
    Q_OBJECT

public:
    CuaSoChinh(User* nguoiDung, LibraryManager& manager, QWidget *cha = nullptr);
    ~CuaSoChinh();

signals:
    void yeuCauDangXuat();

private slots:
    void xuLyChucNang(const QString& bieuTuong, const QString& tenChucNang);
    void veDashboard();

private:
    void thietLapGiaoDien();
    void taoThanhCongCu();
    void ketNoiTinHieu();
    QWidget* taoTrangMuonTra();

    User* nguoiDungHienTai;
    LibraryManager& quanLyThuVien;

    QWidget* vungTrungTam;
    QWidget* thanhCongCu;
    BangDieuHuong* bangDieuHuong;
    BangDieuKhien* bangDieuKhien;
    ThanhTimKiem* thanhTimKiem;

    QStackedWidget* nganXepNoiDung;
    QWidget* trangMuonTra;
    MuonTraSachWidget* muonTraWidget;
};

#endif