#ifndef CUASOCHINHH
#define CUASOCHINHH

#include <QMainWindow>
#include <QStackedWidget>
#include "ui/BangDieuHuong.h"
#include "ui/BangDieuKhien.h"
#include "ui/ThanhTimKiem.h"
#include "ui/QuanLyTaiKhoan.h"
#include "ui/ThongKeBaoCaoWidget.h"
#include "ui/MuonTraSachWidget.h"
#include "ui/ThongBaoQuaHanWidget.h"
#include "models/user.h"
#include "library/LibraryManager.h"

class CuaSoChinh : public QMainWindow {
    Q_OBJECT

public:
    CuaSoChinh(User* nguoiDung, LibraryManager& manager, QWidget *cha = nullptr);
    ~CuaSoChinh();

protected:
    void showEvent(QShowEvent* event) override;

signals:
    void yeuCauDangXuat();

private slots:
    void xuLyChucNang(const QString& bieuTuong, const QString& tenChucNang);

private:
    void thietLapGiaoDien();
    void taoThanhCongCu();
    void ketNoiTinHieu();
    void moTrangTamThoi(QWidget* widget);
    void hienThiCanhBaoQuaHanKhiMoApp();

    User* nguoiDungHienTai;
    LibraryManager& quanLyThuVien;

    QWidget* vungTrungTam;
    QWidget* thanhCongCu;
    BangDieuHuong* bangDieuHuong;
    BangDieuKhien* bangDieuKhien;
    ThanhTimKiem* thanhTimKiem;
    NutThongBao* nutThongBao;

    QStackedWidget* vungChucNang;
    QuanLyTaiKhoan* quanLyTaiKhoan;
    ThongKeBaoCaoWidget* widgetThongKe;
    MuonTraSachWidget* widgetMuonTra;
    bool daThongBaoKhiMoApp;
};

#endif
