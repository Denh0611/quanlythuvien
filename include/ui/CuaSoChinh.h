#ifndef CUASOCHINHH
#define CUASOCHINHH

#include <QMainWindow>
#include <QStackedWidget>
#include "ui/BangDieuHuong.h"
#include "ui/BangDieuKhien.h"
#include "ui/ThanhTimKiem.h"
#include "ui/ThongKeBaoCaoWidget.h"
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

private:
    void thietLapGiaoDien();
    void taoThanhCongCu();
    void ketNoiTinHieu();

    User* nguoiDungHienTai;
    LibraryManager& quanLyThuVien;

    QWidget* vungTrungTam;
    QWidget* thanhCongCu;
    BangDieuHuong* bangDieuHuong;
    BangDieuKhien* bangDieuKhien;
    ThanhTimKiem* thanhTimKiem;

    // Vùng nội dung chức năng (stacked)
    QStackedWidget* vungChucNang;
    ThongKeBaoCaoWidget* widgetThongKe;
};

#endif