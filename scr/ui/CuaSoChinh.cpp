#include "ui/CuaSoChinh.h"
#include "ui/AddUserDialog.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>

CuaSoChinh::CuaSoChinh(User* nguoiDung, LibraryManager& manager, QWidget *cha)
    : QMainWindow(cha), nguoiDungHienTai(nguoiDung), quanLyThuVien(manager) {
    thietLapGiaoDien();
    ketNoiTinHieu();
}

CuaSoChinh::~CuaSoChinh() {
}

void CuaSoChinh::thietLapGiaoDien() {
    setWindowTitle("Hệ Thống Quản Lý Thư Viện");
    setMinimumSize(1024, 600);
    setWindowState(Qt::WindowMaximized);
    setStyleSheet("QMainWindow { background-color: #F8FAF8; }");

    vungTrungTam = new QWidget(this);
    setCentralWidget(vungTrungTam);

    QVBoxLayout* boCucChinh = new QVBoxLayout(vungTrungTam);
    boCucChinh->setContentsMargins(0, 0, 0, 0);
    boCucChinh->setSpacing(0);

    taoThanhCongCu();

    QHBoxLayout* boCucPhanThan = new QHBoxLayout();
    boCucPhanThan->setContentsMargins(0, 0, 0, 0);
    boCucPhanThan->setSpacing(0);

    // Kiểm tra quyền admin
    bool isAdmin = (nguoiDungHienTai->getRole() == "admin");
    bangDieuHuong = new BangDieuHuong(isAdmin, this);
    bangDieuHuong->setMinimumWidth(280);
    bangDieuHuong->setMaximumWidth(280);

    // Khu vực nội dung (stacked: dashboard + các widget chức năng)
    vungChucNang = new QStackedWidget(this);
    vungChucNang->setStyleSheet("background-color: #F3F4F6;");

    QString tenTaiKhoan = QString::fromStdString(nguoiDungHienTai->getUsername());
    bangDieuKhien = new BangDieuKhien(tenTaiKhoan, this);
    widgetThongKe = new ThongKeBaoCaoWidget(quanLyThuVien, this);

    vungChucNang->addWidget(bangDieuKhien); // index 0: dashboard mặc định
    vungChucNang->addWidget(widgetThongKe); // index 1: thống kê

    boCucPhanThan->addWidget(bangDieuHuong);
    boCucPhanThan->addWidget(vungChucNang, 1);

    boCucChinh->addWidget(thanhCongCu);
    boCucChinh->addLayout(boCucPhanThan);
}

void CuaSoChinh::taoThanhCongCu() {
    thanhCongCu = new QWidget(this);
    thanhCongCu->setFixedHeight(65);
    thanhCongCu->setStyleSheet(
        "QWidget {"
        "   background-color: #FFFFFF;"
        "   border-bottom: 1px solid #D1D5DB;"
        "}"
    );

    QHBoxLayout* boCucCongCu = new QHBoxLayout(thanhCongCu);
    boCucCongCu->setContentsMargins(20, 0, 20, 0);
    boCucCongCu->setSpacing(0);

    QWidget* vungTrai = new QWidget(thanhCongCu);
    vungTrai->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    thanhTimKiem = new ThanhTimKiem(thanhCongCu);

    QWidget* vungPhai = new QWidget(thanhCongCu);
    vungPhai->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    QHBoxLayout* boCucPhai = new QHBoxLayout(vungPhai);
    boCucPhai->setContentsMargins(0, 0, 0, 0);
    boCucPhai->setSpacing(15);

    boCucPhai->addStretch();

    QLabel* nhanAnhDaiDien = new QLabel("👤", vungPhai);
    nhanAnhDaiDien->setStyleSheet("font-size: 24px; border: none;");

    QString tenHienThi = QString::fromStdString(nguoiDungHienTai->getUsername());
    QLabel* nhanTenNguoiDung = new QLabel(tenHienThi, vungPhai);
    nhanTenNguoiDung->setStyleSheet("color: #1F2937; font-weight: bold; font-size: 15px; border: none;");

    QPushButton* nutDangXuat = new QPushButton("Logout", vungPhai);
    nutDangXuat->setCursor(Qt::PointingHandCursor);
    nutDangXuat->setStyleSheet(
        "QPushButton {"
        "   background-color: #2E7D32;"
        "   color: #FFFFFF;"
        "   border: none;"
        "   border-radius: 6px;"
        "   padding: 8px 16px;"
        "   font-weight: bold;"
        "   font-size: 13px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #1B5E20;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #145A1A;"
        "}"
    );

    boCucPhai->addWidget(nhanAnhDaiDien);
    boCucPhai->addWidget(nhanTenNguoiDung);
    boCucPhai->addWidget(nutDangXuat);

    boCucCongCu->addWidget(vungTrai);
    boCucCongCu->addWidget(thanhTimKiem);
    boCucCongCu->addWidget(vungPhai);

    connect(nutDangXuat, &QPushButton::clicked, this, &CuaSoChinh::yeuCauDangXuat);
}

void CuaSoChinh::ketNoiTinHieu() {
    // Kết nối tìm kiếm
    connect(thanhTimKiem, &QLineEdit::textChanged, bangDieuHuong, &BangDieuHuong::xuLyTimKiem);

    // Kết nối từ sidebar và dashboard đến slot xử lý chức năng
    connect(bangDieuHuong, &BangDieuHuong::tinHieuChonChucNang,
            this, &CuaSoChinh::xuLyChucNang);
    connect(bangDieuKhien, &BangDieuKhien::chucNangDuocChon,
            this, &CuaSoChinh::xuLyChucNang);

    // Đồng thời, để dashboard nhận lịch sử từ sidebar
    connect(bangDieuHuong, &BangDieuHuong::tinHieuChonChucNang,
            bangDieuKhien, &BangDieuKhien::themTruyCapMoi);
}

void CuaSoChinh::xuLyChucNang(const QString& bieuTuong, const QString& tenChucNang) {
    Q_UNUSED(bieuTuong);

    // ── Các chức năng Thống kê / Báo cáo ────────────────────────
    if (tenChucNang == "Tổng quan thống kê") {
        vungChucNang->setCurrentWidget(widgetThongKe);
        widgetThongKe->chuyenTabTongQuan();
        return;
    }
    if (tenChucNang == "Sách đang được mượn") {
        vungChucNang->setCurrentWidget(widgetThongKe);
        widgetThongKe->chuyenTabDangMuon();
        return;
    }
    if (tenChucNang == "Sách quá hạn") {
        vungChucNang->setCurrentWidget(widgetThongKe);
        widgetThongKe->chuyenTabQuaHan();
        return;
    }
    if (tenChucNang == "Xuất báo cáo") {
        vungChucNang->setCurrentWidget(widgetThongKe);
        widgetThongKe->chuyenTabXuatBaoCao();
        return;
    }

    // ── Chức năng Admin ──────────────────────────────────────────
    if (tenChucNang == "Thêm tài khoản") {
        // Quay về dashboard trước
        vungChucNang->setCurrentWidget(bangDieuKhien);
        // Chỉ admin mới được phép
        if (nguoiDungHienTai->getRole() != "admin") {
            QMessageBox::warning(this, "Lỗi", "Bạn không có quyền thực hiện chức năng này.");
            return;
        }
        AddUserDialog dialog(quanLyThuVien, this);
        dialog.exec();
        return;
    }

    // ── Các chức năng khác (chưa triển khai) ────────────────────
    // Quay về dashboard khi chọn chức năng chưa có
    vungChucNang->setCurrentWidget(bangDieuKhien);
    QMessageBox::information(this, "Chức năng", "Bạn đã chọn: " + tenChucNang + "\nChức năng đang phát triển.");
}