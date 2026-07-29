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
#include <QStackedWidget>

// Biến tĩnh dùng nội bộ để quản lý StackedWidget chuyển trang mượt mà
static QStackedWidget* mainStack = nullptr;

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

    // 1. Sidebar bên trái
    bool isAdmin = (nguoiDungHienTai->getRole() == "admin");
    bangDieuHuong = new BangDieuHuong(isAdmin, this);
    bangDieuHuong->setMinimumWidth(280);
    bangDieuHuong->setMaximumWidth(280);

    // 2. Dashboard màn hình chính
    QString tenTaiKhoan = QString::fromStdString(nguoiDungHienTai->getUsername());
    bangDieuKhien = new BangDieuKhien(tenTaiKhoan, this);

    // 3. Khởi tạo QStackedWidget làm trình quản lý trang Pro
    mainStack = new QStackedWidget(this);
    mainStack->addWidget(bangDieuKhien); // Trang 0: Dashboard chính

    boCucPhanThan->addWidget(bangDieuHuong);
    boCucPhanThan->addWidget(mainStack, 1); // Đưa StackedWidget vào vùng làm việc chính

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
        "QPushButton:hover { background-color: #1B5E20; }"
        "QPushButton:pressed { background-color: #145A1A; }"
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
    connect(thanhTimKiem, &QLineEdit::textChanged, bangDieuHuong, &BangDieuHuong::xuLyTimKiem);
    connect(bangDieuHuong, &BangDieuHuong::tinHieuChonChucNang, this, &CuaSoChinh::xuLyChucNang);
    connect(bangDieuKhien, &BangDieuKhien::chucNangDuocChon, this, &CuaSoChinh::xuLyChucNang);
    connect(bangDieuHuong, &BangDieuHuong::tinHieuChonChucNang, bangDieuKhien, &BangDieuKhien::themTruyCapMoi);
}

void CuaSoChinh::xuLyChucNang(const QString& bieuTuong, const QString& tenChucNang) {
    Q_UNUSED(bieuTuong);
    QString ten = tenChucNang.trimmed();

    if (ten == "Thêm tài khoản") {
        if (nguoiDungHienTai->getRole() != "admin") {
            QMessageBox::warning(this, "Lỗi", "Bạn không có quyền thực hiện chức năng này.");
            return;
        }
        AddUserDialog dialog(quanLyThuVien, this);
        dialog.exec();
    }
    // =========================================================
    // 1. CHỨC NĂNG THÊM SÁCH (Chuyển Tab StackedWidget)
    // =========================================================
    else if (ten.contains("Thêm sách", Qt::CaseInsensitive)) {
        // Nếu đang mở form cũ thì dọn dẹp trước khi tạo mới để tránh trùng lặp
        if (mainStack->count() > 1) {
            QWidget* oldWidget = mainStack->widget(1);
            mainStack->removeWidget(oldWidget);
            oldWidget->deleteLater();
        }

        BookFormWidget* bookForm = new BookFormWidget(this);
        bookForm->setLibraryManager(&quanLyThuVien);
        mainStack->addWidget(bookForm);
        mainStack->setCurrentWidget(bookForm); // Chuyển hẳn sang trang làm việc mới

        // Xử lý nút Hủy
        connect(bookForm, &BookFormWidget::formClosed, this, [bookForm]() {
            mainStack->setCurrentIndex(0); // Quay về Dashboard
            mainStack->removeWidget(bookForm);
            bookForm->deleteLater();
        });

        // Xử lý nút Lưu (Chỉ hiện chữ)
    connect(bookForm, &BookFormWidget::saveRequested, this, [this, bookForm](Book newBook) {
        quanLyThuVien.addBook(newBook);
        bookForm->setStatus(true, "Thêm sách thành công!"); 
    });
    }
    // =========================================================
    // 2. CHỨC NĂNG SỬA THÔNG TIN SÁCH (Giao diện Master-Detail)
    // =========================================================
    else if (ten.contains("Sửa", Qt::CaseInsensitive) && ten.contains("sách", Qt::CaseInsensitive)) {
        if (mainStack->count() > 1) {
            QWidget* oldWidget = mainStack->widget(1);
            mainStack->removeWidget(oldWidget);
            oldWidget->deleteLater();
        }

        BookEditWidget* editWidget = new BookEditWidget(quanLyThuVien, this);
        mainStack->addWidget(editWidget);
        mainStack->setCurrentWidget(editWidget);

        // Xử lý nút quay lại
        connect(editWidget, &BookEditWidget::formClosed, this, [this, editWidget]() {
            mainStack->setCurrentIndex(0);
            mainStack->removeWidget(editWidget);
            editWidget->deleteLater();
        });
    }
    // =========================================================
    // 3. CHỨC NĂNG XÓA SÁCH (Giao diện Card Info)
    // =========================================================
    else if (ten.contains("Xóa sách", Qt::CaseInsensitive)) {
        // Dọn dẹp form hiện tại nếu có
        if (mainStack->count() > 1) {
            QWidget* oldWidget = mainStack->widget(1);
            mainStack->removeWidget(oldWidget);
            oldWidget->deleteLater();
        }

        // Gọi UI Xóa sách mới
        BookDeleteWidget* deleteWidget = new BookDeleteWidget(quanLyThuVien, this);
        mainStack->addWidget(deleteWidget);
        mainStack->setCurrentWidget(deleteWidget);

        // Xử lý nút quay lại Dashboard
        connect(deleteWidget, &BookDeleteWidget::formClosed, this, [this, deleteWidget]() {
            mainStack->setCurrentIndex(0);
            mainStack->removeWidget(deleteWidget);
            deleteWidget->deleteLater();
        });
    }
    // =========================================================
    // 4. CHỨC NĂNG TÌM SÁCH (Dùng Giao diện Bảng dữ liệu Pro)
    // =========================================================
    else if (ten.contains("Tìm sách", Qt::CaseInsensitive)) {
        if (mainStack->count() > 1) {
            QWidget* oldWidget = mainStack->widget(1);
            mainStack->removeWidget(oldWidget);
            oldWidget->deleteLater();
        }

        BookSearchWidget* searchWidget = new BookSearchWidget(quanLyThuVien, this);
        mainStack->addWidget(searchWidget);
        mainStack->setCurrentWidget(searchWidget); // Chuyển sang màn hình tìm kiếm

        // Xử lý nút Quay lại
        connect(searchWidget, &BookSearchWidget::formClosed, this, [this, searchWidget]() {
            mainStack->setCurrentIndex(0); // Quay về Dashboard
            mainStack->removeWidget(searchWidget);
            searchWidget->deleteLater();
        });
    }
    else {
        QMessageBox::information(this, "Chức năng", "Bạn đã chọn: " + tenChucNang + "\nChức năng đang phát triển.");
    }
}