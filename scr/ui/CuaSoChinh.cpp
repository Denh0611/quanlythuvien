#include "ui/CuaSoChinh.h"
#include "ui/AddUserDialog.h"
#include "ui/BookFormWidget.h"
#include "ui/BookSearchWidget.h"
#include "ui/BookDeleteWidget.h"
#include "ui/BookEditWidget.h"
#include <QInputDialog>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>

static const int SO_TRANG_CO_DINH = 4;

CuaSoChinh::CuaSoChinh(User* nguoiDung, LibraryManager& manager, QWidget *cha)
    : QMainWindow(cha), nguoiDungHienTai(nguoiDung), quanLyThuVien(manager), daThongBaoKhiMoApp(false) {
    thietLapGiaoDien();
    ketNoiTinHieu();
}

CuaSoChinh::~CuaSoChinh() {
}

void CuaSoChinh::showEvent(QShowEvent* event) {
    QMainWindow::showEvent(event);
    if (!daThongBaoKhiMoApp) {
        daThongBaoKhiMoApp = true;
        hienThiCanhBaoQuaHanKhiMoApp();
    }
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

    bool isAdmin = (nguoiDungHienTai->getRole() == "admin");
    bangDieuHuong = new BangDieuHuong(isAdmin, this);
    bangDieuHuong->setMinimumWidth(280);
    bangDieuHuong->setMaximumWidth(280);

    QString tenTaiKhoan = QString::fromStdString(nguoiDungHienTai->getUsername());
    bangDieuKhien = new BangDieuKhien(tenTaiKhoan, this);

    quanLyTaiKhoan = new QuanLyTaiKhoan(quanLyThuVien, this);
    widgetThongKe = new ThongKeBaoCaoWidget(quanLyThuVien, this);
    widgetMuonTra = new MuonTraSachWidget(quanLyThuVien, this);

    vungChucNang = new QStackedWidget(this);
    vungChucNang->setStyleSheet("background-color: #F3F4F6;");

    vungChucNang->addWidget(bangDieuKhien);
    vungChucNang->addWidget(quanLyTaiKhoan);
    vungChucNang->addWidget(widgetThongKe);
    vungChucNang->addWidget(widgetMuonTra);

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

    nutThongBao = new NutThongBao(quanLyThuVien, vungPhai);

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
        "QPushButton:hover { background-color: #1B5E20; }"
        "QPushButton:pressed { background-color: #145A1A; }"
    );

    boCucPhai->addWidget(nutThongBao);
    boCucPhai->addWidget(nhanAnhDaiDien);
    boCucPhai->addWidget(nhanTenNguoiDung);
    boCucPhai->addWidget(nutDangXuat);

    boCucCongCu->addWidget(vungTrai);
    boCucCongCu->addWidget(thanhTimKiem);
    boCucCongCu->addWidget(vungPhai);

    connect(nutDangXuat, &QPushButton::clicked, this, &CuaSoChinh::yeuCauDangXuat);
}

void CuaSoChinh::ketNoiTinHieu() {
    connect(thanhTimKiem, &QLineEdit::textChanged, bangDieuHuong, &BangDieuHuong::xuLyTimKiem);
    connect(bangDieuHuong, &BangDieuHuong::tinHieuChonChucNang, this, &CuaSoChinh::xuLyChucNang);
    connect(bangDieuKhien, &BangDieuKhien::chucNangDuocChon, this, &CuaSoChinh::xuLyChucNang);
    connect(bangDieuHuong, &BangDieuHuong::tinHieuChonChucNang, bangDieuKhien, &BangDieuKhien::themTruyCapMoi);
    connect(nutThongBao, &NutThongBao::yeuCauMoTabQuaHan, this, [this]() {
        xuLyChucNang("", "Sách quá hạn");
    });
}

void CuaSoChinh::hienThiCanhBaoQuaHanKhiMoApp() {
    auto overdueList = quanLyThuVien.getOverdueDetails();
    int count = static_cast<int>(overdueList.size());
    if (count > 0) {
        QMessageBox thongBao(this);
        thongBao.setWindowTitle("⚠️ Cảnh Báo Sách Quá Hạn");
        thongBao.setIcon(QMessageBox::Warning);
        thongBao.setText(QString("<h3>⚠️ Hệ Thống Ghi Nhận Sách Quá Hạn!</h3>"
                                 "<p>Hôm nay có <b>%1 trường hợp mượn quá hạn</b> chưa trả sách.</p>"
                                 "<p>Vui lòng kiểm tra nút chuông 🔔 thông báo hoặc truy cập tab <b>Thống Kê & Báo Cáo</b> để xử lý.</p>").arg(count));

        QPushButton* nutXem = thongBao.addButton("📊 Xem Danh Sách Quá Hạn", QMessageBox::AcceptRole);
        QPushButton* nutDong = thongBao.addButton("Để sau", QMessageBox::RejectRole);

        nutXem->setStyleSheet(
            "QPushButton {"
            "  background-color: #1E3A8A; color: white; font-weight: bold; border-radius: 6px; padding: 6px 14px;"
            "}"
            "QPushButton:hover { background-color: #2563EB; }"
        );
        nutDong->setStyleSheet("QPushButton { border-radius: 6px; padding: 6px 14px; }");

        thongBao.exec();
        if (thongBao.clickedButton() == nutXem) {
            xuLyChucNang("", "Sách quá hạn");
        }
    }
}

void CuaSoChinh::moTrangTamThoi(QWidget* widget) {
    if (vungChucNang->count() > SO_TRANG_CO_DINH) {
        QWidget* oldWidget = vungChucNang->widget(SO_TRANG_CO_DINH);
        vungChucNang->removeWidget(oldWidget);
        oldWidget->deleteLater();
    }
    vungChucNang->addWidget(widget);
    vungChucNang->setCurrentWidget(widget);
}

void CuaSoChinh::xuLyChucNang(const QString& bieuTuong, const QString& tenChucNang) {
    Q_UNUSED(bieuTuong);
    QString ten = tenChucNang.trimmed();

    if (ten == "Thêm tài khoản") {
        if (nguoiDungHienTai->getRole() != "admin") {
            QMessageBox::warning(this, "Lỗi", "Bạn không có quyền thực hiện chức năng này.");
            return;
        }
        vungChucNang->setCurrentWidget(quanLyTaiKhoan);
        return;
    }

    if (ten == "Tổng quan thống kê") {
        vungChucNang->setCurrentWidget(widgetThongKe);
        widgetThongKe->chuyenTabTongQuan();
        return;
    }
    if (ten == "Sách đang được mượn") {
        vungChucNang->setCurrentWidget(widgetThongKe);
        widgetThongKe->chuyenTabDangMuon();
        return;
    }
    if (ten == "Sách quá hạn") {
        vungChucNang->setCurrentWidget(widgetThongKe);
        widgetThongKe->chuyenTabQuaHan();
        return;
    }
    if (ten == "Xuất báo cáo") {
        vungChucNang->setCurrentWidget(widgetThongKe);
        widgetThongKe->chuyenTabXuatBaoCao();
        return;
    }

    if (ten == "Mượn sách") {
        vungChucNang->setCurrentWidget(widgetMuonTra);
        widgetMuonTra->chuyenTabMuon();
        return;
    }
    if (ten == "Trả sách") {
        vungChucNang->setCurrentWidget(widgetMuonTra);
        widgetMuonTra->chuyenTabTra();
        return;
    }

    if (ten.contains("Thêm sách", Qt::CaseInsensitive)) {
        BookFormWidget* bookForm = new BookFormWidget(this);
        bookForm->setLibraryManager(&quanLyThuVien);
        moTrangTamThoi(bookForm);

        connect(bookForm, &BookFormWidget::formClosed, this, [this, bookForm]() {
            vungChucNang->setCurrentIndex(0);
            vungChucNang->removeWidget(bookForm);
            bookForm->deleteLater();
        });

        connect(bookForm, &BookFormWidget::saveRequested, this, [this, bookForm](Book newBook) {

            bool ok = quanLyThuVien.addBook(newBook);
            if (ok) {
                bookForm->setStatus(true, "Thêm sách thành công!");
            } else {
                bookForm->setStatus(false, "Thêm sách thất bại: Mã sách đã tồn tại!");
            }
        });
        return;
    }

    if (ten.contains("Sửa", Qt::CaseInsensitive) && ten.contains("sách", Qt::CaseInsensitive)) {
        BookEditWidget* editWidget = new BookEditWidget(quanLyThuVien, this);
        moTrangTamThoi(editWidget);

        connect(editWidget, &BookEditWidget::formClosed, this, [this, editWidget]() {
            vungChucNang->setCurrentIndex(0);
            vungChucNang->removeWidget(editWidget);
            editWidget->deleteLater();
        });
        return;
    }

    if (ten.contains("Xóa sách", Qt::CaseInsensitive)) {
        BookDeleteWidget* deleteWidget = new BookDeleteWidget(quanLyThuVien, this);
        moTrangTamThoi(deleteWidget);

        connect(deleteWidget, &BookDeleteWidget::formClosed, this, [this, deleteWidget]() {
            vungChucNang->setCurrentIndex(0);
            vungChucNang->removeWidget(deleteWidget);
            deleteWidget->deleteLater();
        });
        return;
    }

    if (ten.contains("Tìm sách", Qt::CaseInsensitive)) {
        BookSearchWidget* searchWidget = new BookSearchWidget(quanLyThuVien, this);
        moTrangTamThoi(searchWidget);

        connect(searchWidget, &BookSearchWidget::formClosed, this, [this, searchWidget]() {
            vungChucNang->setCurrentIndex(0);
            vungChucNang->removeWidget(searchWidget);
            searchWidget->deleteLater();
        });
        return;
    }

    vungChucNang->setCurrentIndex(0);
    QMessageBox::information(this, "Chức năng", "Bạn đã chọn: " + tenChucNang + "\nChức năng đang phát triển.");
}
