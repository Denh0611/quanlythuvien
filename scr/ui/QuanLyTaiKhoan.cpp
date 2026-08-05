#include "ui/QuanLyTaiKhoan.h"
#include "models/admin.h"
#include "models/librarian.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QHeaderView>
#include <QScrollArea>
#include <QStackedWidget>

QuanLyTaiKhoan::QuanLyTaiKhoan(LibraryManager& manager, QWidget* parent)
    : QWidget(parent), quanLyThuVien(manager), hangHienTaiDuocChon(-1),
      tenTaiKhoanDangSua("")
{
    khoiTaoGiaoDien();
}

void QuanLyTaiKhoan::khoiTaoGiaoDien() {
    QVBoxLayout* boCucChinh = new QVBoxLayout(this);
    boCucChinh->setContentsMargins(0, 0, 0, 0);
    boCucChinh->setSpacing(0);

    stackedWidget = new QStackedWidget(this);
    
    taoViewChinh();
    taoViewSua();

    stackedWidget->addWidget(viewChinh);
    stackedWidget->addWidget(viewSua);
    stackedWidget->setCurrentWidget(viewChinh);

    boCucChinh->addWidget(stackedWidget);
}

void QuanLyTaiKhoan::taoViewChinh() {
    viewChinh = new QWidget(this);
    QVBoxLayout* boCuc = new QVBoxLayout(viewChinh);
    boCuc->setContentsMargins(30, 30, 30, 30);
    boCuc->setSpacing(20);

    // ===== TIÊU ĐỀ =====
    QLabel* nhanTieuDe = new QLabel("👤 Quản Lý Tài Khoản Hệ Thống", this);
    QFont phongTieuDe = nhanTieuDe->font();
    phongTieuDe.setPointSize(20);
    phongTieuDe.setBold(true);
    nhanTieuDe->setFont(phongTieuDe);
    nhanTieuDe->setStyleSheet("color: #1F2937;");
    boCuc->addWidget(nhanTieuDe);

    // ===== FORM THÊM TÀI KHOẢN (CỐ ĐỊNH) =====
    QGroupBox* nhomThemTaiKhoan = new QGroupBox("➕ Thêm Tài Khoản Mới", this);
    nhomThemTaiKhoan->setStyleSheet(
        "QGroupBox {"
        "   border: 2px solid #E5E7EB;"
        "   border-radius: 8px;"
        "   margin-top: 12px;"
        "   padding-top: 12px;"
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #F0FDF4, stop:1 #DCFCE7);"
        "}"
        "QGroupBox::title {"
        "   subcontrol-origin: margin;"
        "   subcontrol-position: top left;"
        "   left: 12px;"
        "   padding: 0px 4px;"
        "   color: #15803D;"
        "   font-weight: bold;"
        "}"
    );
    nhomThemTaiKhoan->setMinimumHeight(260);

    QFormLayout* formThemTaiKhoan = new QFormLayout(nhomThemTaiKhoan);
    formThemTaiKhoan->setSpacing(12);

    nhapTenDangNhap = new QLineEdit(this);
    nhapTenDangNhap->setPlaceholderText("Nhập tên đăng nhập...");
    nhapTenDangNhap->setMinimumHeight(40);
    nhapTenDangNhap->setStyleSheet(
        "QLineEdit {"
        "   border: 2px solid #D1D5DB;"
        "   border-radius: 6px;"
        "   padding: 10px;"
        "   background: white;"
        "   color: #1F2937;"
        "   font-size: 13px;"
        "}"
        "QLineEdit:focus {"
        "   border: 2px solid #22C55E;"
        "   background: #F0FDF4;"
        "   color: #1F2937;"
        "}"
    );

    nhapMatKhau = new QLineEdit(this);
    nhapMatKhau->setPlaceholderText("Nhập mật khẩu...");
    nhapMatKhau->setEchoMode(QLineEdit::Password);
    nhapMatKhau->setMinimumHeight(40);
    nhapMatKhau->setStyleSheet(
        "QLineEdit {"
        "   border: 2px solid #D1D5DB;"
        "   border-radius: 6px;"
        "   padding: 10px;"
        "   background: white;"
        "   color: #1F2937;"
        "   font-size: 13px;"
        "}"
        "QLineEdit:focus {"
        "   border: 2px solid #22C55E;"
        "   background: #F0FDF4;"
        "   color: #1F2937;"
        "}"
    );

    chonVaiTro = new QComboBox(this);
    chonVaiTro->addItem("👨‍💼 Thủ thư (Librarian)", "librarian");
    chonVaiTro->addItem("⚙️ Quản trị viên (Admin)", "admin");
    chonVaiTro->setMinimumHeight(40);
    chonVaiTro->setStyleSheet(
        "QComboBox {"
        "   border: 2px solid #D1D5DB;"
        "   border-radius: 6px;"
        "   padding: 8px;"
        "   background: white;"
        "   color: #1F2937;"
        "   font-size: 13px;"
        "}"
        "QComboBox:focus {"
        "   border: 2px solid #22C55E;"
        "}"
        "QComboBox QAbstractItemView {"
        "   background: white;"
        "   color: #1F2937;"
        "   selection-background-color: #DCFCE7;"
        "   selection-color: #15803D;"
        "   border: 1px solid #D1D5DB;"
        "   outline: none;"
        "}"
    );

    formThemTaiKhoan->addRow("Tên đăng nhập:", nhapTenDangNhap);
    formThemTaiKhoan->addRow("Mật khẩu:", nhapMatKhau);
    formThemTaiKhoan->addRow("Vai trò:", chonVaiTro);

    nutThem = new QPushButton("💾 Lưu Tài Khoản", this);
    nutThem->setCursor(Qt::PointingHandCursor);
    nutThem->setMinimumHeight(45);
    nutThem->setStyleSheet(
        "QPushButton {"
    "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #22C55E, stop:1 #15803D);"
    "   color: white;"
    "   border: none;"
    "   border-radius: 6px;"
    "   padding: 8px 16px;" 
    "   font-weight: bold;"
    "   font-size: 14px;"
    "}"
        "QPushButton:hover {"
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #16A34A, stop:1 #0F5928);"
        "}"
        "QPushButton:pressed {"
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #0F5928, stop:1 #0D3E1F);"
        "}"
    );
    connect(nutThem, &QPushButton::clicked, this, &QuanLyTaiKhoan::themTaiKhoan);

    nhanThongBao = new QLabel(this);
    nhanThongBao->setStyleSheet("color: #DC2626; font-size: 12px; font-weight: bold;");
    nhanThongBao->hide();

    formThemTaiKhoan->addRow(nhanThongBao);
    formThemTaiKhoan->addRow(nutThem);

    boCuc->addWidget(nhomThemTaiKhoan);

    // ===== BẢNG HIỂN THỊ TÀI KHOẢN (CÓ SCROLL) =====
    QGroupBox* nhomBangTaiKhoan = new QGroupBox("📋 Danh Sách Tài Khoản", this);
    nhomBangTaiKhoan->setStyleSheet(
        "QGroupBox {"
        "   border: 2px solid #E5E7EB;"
        "   border-radius: 8px;"
        "   margin-top: 12px;"
        "   padding-top: 12px;"
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #F8FAFC, stop:1 #F1F5F9);"
        "}"
        "QGroupBox::title {"
        "   subcontrol-origin: margin;"
        "   subcontrol-position: top left;"
        "   left: 12px;"
        "   padding: 0px 4px;"
        "   color: #0F172A;"
        "   font-weight: bold;"
        "}"
    );

    QVBoxLayout* boCucBang = new QVBoxLayout(nhomBangTaiKhoan);

    bangTaiKhoan = new QTableWidget(this);
    bangTaiKhoan->setColumnCount(5);
    bangTaiKhoan->setHorizontalHeaderLabels({"STT", "Tên Đăng Nhập", "Vai Trò", "Trạng Thái", "Hành Động"});
    bangTaiKhoan->setSelectionBehavior(QAbstractItemView::SelectRows);
    bangTaiKhoan->setSelectionMode(QAbstractItemView::SingleSelection);
    bangTaiKhoan->horizontalHeader()->setStretchLastSection(false);
    bangTaiKhoan->setColumnWidth(0, 40);
    bangTaiKhoan->setColumnWidth(1, 150);
    bangTaiKhoan->setColumnWidth(2, 150);
    bangTaiKhoan->setColumnWidth(3, 100);
    bangTaiKhoan->setColumnWidth(4, 200);
    bangTaiKhoan->setMaximumHeight(350);
    bangTaiKhoan->setStyleSheet(
        "QTableWidget {"
        "   border: 1px solid #E5E7EB;"
        "   border-radius: 6px;"
        "   background: white;"
        "   gridline-color: #E5E7EB;"
        "}"
        "QTableWidget::item {"
        "   padding: 8px;"
        "   border-bottom: 1px solid #E5E7EB;"
        "   color: #1F2937;"
        "}"
        "QTableWidget::item:selected {"
        "   background: #DBEAFE;"
        "   color: #1F2937;"
        "}"
        "QHeaderView::section {"
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #F3F4F6, stop:1 #E5E7EB);"
        "   padding: 8px;"
        "   border: none;"
        "   border-right: 1px solid #D1D5DB;"
        "   font-weight: bold;"
        "   color: #1F2937;"
        "}"
        "QScrollBar:vertical {"
        "   border: none;"
        "   background: #F3F4F6;"
        "   width: 12px;"
        "   margin: 0px 0px 0px 0px;"
        "}"
        "QScrollBar::handle:vertical {"
        "   background: #22C55E;"
        "   border-radius: 6px;"
        "   min-height: 20px;"
        "}"
        "QScrollBar::handle:vertical:hover {"
        "   background: #16A34A;"
        "}"
    );
    connect(bangTaiKhoan, &QTableWidget::cellClicked, this, &QuanLyTaiKhoan::chonHangBang);

    boCucBang->addWidget(bangTaiKhoan);

    // Nút hành động
    QHBoxLayout* boCucNutHanhDong = new QHBoxLayout();
    boCucNutHanhDong->addStretch();

    nutSua = new QPushButton("✏️ Sửa", this);
    nutSua->setCursor(Qt::PointingHandCursor);
    nutSua->setEnabled(false);
    nutSua->setStyleSheet(
        "QPushButton {"
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #3B82F6, stop:1 #1D4ED8);"
        "   color: white;"
        "   border: none;"
        "   border-radius: 6px;"
        "   padding: 10px 20px;"
        "   font-weight: bold;"
        "   font-size: 13px;"
        "}"
        "QPushButton:hover:!disabled {"
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #2563EB, stop:1 #1E40AF);"
        "}"
        "QPushButton:pressed {"
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #1E40AF, stop:1 #172554);"
        "}"
        "QPushButton:disabled {"
        "   background: #BFDBFE;"
        "   color: #93C5FD;"
        "}"
    );
    connect(nutSua, &QPushButton::clicked, this, &QuanLyTaiKhoan::suaTaiKhoan);

    nutXoa = new QPushButton("🗑️ Xóa", this);
    nutXoa->setCursor(Qt::PointingHandCursor);
    nutXoa->setEnabled(false);
    nutXoa->setStyleSheet(
        "QPushButton {"
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #EF4444, stop:1 #DC2626);"
        "   color: white;"
        "   border: none;"
        "   border-radius: 6px;"
        "   padding: 10px 20px;"
        "   font-weight: bold;"
        "   font-size: 13px;"
        "}"
        "QPushButton:hover:!disabled {"
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #F87171, stop:1 #EF4444);"
        "}"
        "QPushButton:pressed {"
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #991B1B, stop:1 #7F1D1D);"
        "}"
        "QPushButton:disabled {"
        "   background: #FECACA;"
        "   color: #FCA5A5;"
        "}"
    );
    connect(nutXoa, &QPushButton::clicked, this, &QuanLyTaiKhoan::xoaTaiKhoan);

    boCucNutHanhDong->addWidget(nutSua);
    boCucNutHanhDong->addWidget(nutXoa);
    boCucBang->addLayout(boCucNutHanhDong);

    boCuc->addWidget(nhomBangTaiKhoan);
    boCuc->addStretch();
    
    hienThiBangTaiKhoan();
}

void QuanLyTaiKhoan::taoViewSua() {
    viewSua = new QWidget(this);
    QVBoxLayout* boCuc = new QVBoxLayout(viewSua);
    boCuc->setContentsMargins(30, 30, 30, 30);
    boCuc->setSpacing(20);

    // ===== TIÊU ĐỀ =====
    QLabel* nhanTieuDe = new QLabel("✏️ Chỉnh Sửa Tài Khoản", this);
    QFont phongTieuDe = nhanTieuDe->font();
    phongTieuDe.setPointSize(20);
    phongTieuDe.setBold(true);
    nhanTieuDe->setFont(phongTieuDe);
    nhanTieuDe->setStyleSheet("color: #1F2937;");
    boCuc->addWidget(nhanTieuDe);

    // ===== FORM SỬA TÀI KHOẢN =====
    QGroupBox* nhomSua = new QGroupBox("📝 Thông Tin Tài Khoản", this);
    nhomSua->setStyleSheet(
        "QGroupBox {"
        "   border: 2px solid #3B82F6;"
        "   border-radius: 8px;"
        "   margin-top: 12px;"
        "   padding-top: 12px;"
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #EFF6FF, stop:1 #DBEAFE);"
        "}"
        "QGroupBox::title {"
        "   subcontrol-origin: margin;"
        "   subcontrol-position: top left;"
        "   left: 12px;"
        "   padding: 0px 4px;"
        "   color: #1E40AF;"
        "   font-weight: bold;"
        "}"
    );

    QFormLayout* formSua = new QFormLayout(nhomSua);
    formSua->setSpacing(12);

    nhanTenTaiKhoanSua = new QLabel(this);
    nhanTenTaiKhoanSua->setStyleSheet("color: #1E40AF; font-weight: bold; font-size: 14px;");

    nhapTenDangNhapSua = new QLineEdit(this);
    nhapTenDangNhapSua->setReadOnly(true);
    nhapTenDangNhapSua->setStyleSheet(
        "QLineEdit {"
        "   border: 2px solid #BFDBFE;"
        "   border-radius: 6px;"
        "   padding: 10px;"
        "   background: #F0F9FF;"
        "   font-size: 13px;"
        "   color: #164E63;"
        "}"
    );

    nhapMatKhauSua = new QLineEdit(this);
    nhapMatKhauSua->setPlaceholderText("Nhập mật khẩu mới (để trống nếu không thay đổi)...");
    nhapMatKhauSua->setEchoMode(QLineEdit::Password);
    nhapMatKhauSua->setStyleSheet(
        "QLineEdit {"
        "   border: 2px solid #BFDBFE;"
        "   border-radius: 6px;"
        "   padding: 10px;"
        "   background: white;"
        "   color: #1F2937;"
        "   font-size: 13px;"
        "}"
        "QLineEdit:focus {"
        "   border: 2px solid #3B82F6;"
        "   background: #EFF6FF;"
        "   color: #1F2937;"
        "}"
    );

    chonVaiTroSua = new QComboBox(this);
    chonVaiTroSua->addItem("👨‍💼 Thủ thư (Librarian)", "librarian");
    chonVaiTroSua->addItem("⚙️ Quản trị viên (Admin)", "admin");
    chonVaiTroSua->setStyleSheet(
        "QComboBox {"
        "   border: 2px solid #BFDBFE;"
        "   border-radius: 6px;"
        "   padding: 8px;"
        "   background: white;"
        "   color: #1F2937;"
        "   font-size: 13px;"
        "}"
        "QComboBox:focus {"
        "   border: 2px solid #3B82F6;"
        "}"
        "QComboBox QAbstractItemView {"
        "   background: white;"
        "   color: #1F2937;"
        "   selection-background-color: #DBEAFE;"
        "   selection-color: #1E40AF;"
        "   border: 1px solid #BFDBFE;"
        "   outline: none;"
        "}"
    );

    formSua->addRow("Tên đăng nhập:", nhapTenDangNhapSua);
    formSua->addRow("Mật khẩu mới:", nhapMatKhauSua);
    formSua->addRow("Vai trò:", chonVaiTroSua);

    boCuc->addWidget(nhomSua);

    // Nút hành động
    QHBoxLayout* boCucNut = new QHBoxLayout();
    boCucNut->addStretch();

    nutLuuSua = new QPushButton("💾 Lưu Thay Đổi", this);
    nutLuuSua->setCursor(Qt::PointingHandCursor);
    nutLuuSua->setStyleSheet(
        "QPushButton {"
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #22C55E, stop:1 #15803D);"
        "   color: white;"
        "   border: none;"
        "   border-radius: 6px;"
        "   padding: 10px 24px;"
        "   font-weight: bold;"
        "   font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #16A34A, stop:1 #0F5928);"
        "}"
    );
    connect(nutLuuSua, &QPushButton::clicked, this, &QuanLyTaiKhoan::luuSuaDoiTaiKhoan);

    nutHuyBo = new QPushButton("✕ Hủy", this);
    nutHuyBo->setCursor(Qt::PointingHandCursor);
    nutHuyBo->setStyleSheet(
        "QPushButton {"
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #9CA3AF, stop:1 #6B7280);"
        "   color: white;"
        "   border: none;"
        "   border-radius: 6px;"
        "   padding: 10px 24px;"
        "   font-weight: bold;"
        "   font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #6B7280, stop:1 #4B5563);"
        "}"
    );
    connect(nutHuyBo, &QPushButton::clicked, this, &QuanLyTaiKhoan::huyBoSuaDoiTaiKhoan);

    boCucNut->addWidget(nutLuuSua);
    boCucNut->addWidget(nutHuyBo);
    boCuc->addLayout(boCucNut);
    boCuc->addStretch();
}

void QuanLyTaiKhoan::hienThiBangTaiKhoan() {
    bangTaiKhoan->setRowCount(0);

    auto& danhSachNguoiDung = quanLyThuVien.getAllUsers();
    int chiSoHang = 0;

    for (const auto& nguoiDung : danhSachNguoiDung) {
        bangTaiKhoan->insertRow(chiSoHang);

        // STT
        QTableWidgetItem* itemSTT = new QTableWidgetItem(QString::number(chiSoHang + 1));
        itemSTT->setFlags(itemSTT->flags() & ~Qt::ItemIsEditable);
        itemSTT->setForeground(QColor("#1F2937"));
        bangTaiKhoan->setItem(chiSoHang, 0, itemSTT);

        // Tên đăng nhập
        QTableWidgetItem* itemTen = new QTableWidgetItem(QString::fromStdString(nguoiDung->getUsername()));
        itemTen->setFlags(itemTen->flags() & ~Qt::ItemIsEditable);
        itemTen->setForeground(QColor("#1F2937"));
        bangTaiKhoan->setItem(chiSoHang, 1, itemTen);

        // Vai trò
        QString vaiTro = QString::fromStdString(nguoiDung->getRole());
        if (vaiTro == "admin") vaiTro = "⚙️ Admin";
        else vaiTro = "👨‍💼 Thủ thư";
        QTableWidgetItem* itemVaiTro = new QTableWidgetItem(vaiTro);
        itemVaiTro->setFlags(itemVaiTro->flags() & ~Qt::ItemIsEditable);
        itemVaiTro->setForeground(QColor("#1F2937"));
        bangTaiKhoan->setItem(chiSoHang, 2, itemVaiTro);

        // Trạng thái
        QTableWidgetItem* itemTrangThai = new QTableWidgetItem("✓ Hoạt động");
        itemTrangThai->setFlags(itemTrangThai->flags() & ~Qt::ItemIsEditable);
        itemTrangThai->setForeground(QColor("#16A34A"));
        bangTaiKhoan->setItem(chiSoHang, 3, itemTrangThai);

        // Hành động
        QTableWidgetItem* itemHanhDong = new QTableWidgetItem("");
        itemHanhDong->setFlags(itemHanhDong->flags() & ~Qt::ItemIsEditable);
        itemHanhDong->setForeground(QColor("#1F2937"));
        bangTaiKhoan->setItem(chiSoHang, 4, itemHanhDong);

        chiSoHang++;
    }
}

void QuanLyTaiKhoan::themTaiKhoan() {
    QString tenDangNhap = nhapTenDangNhap->text().trimmed();
    QString matKhau = nhapMatKhau->text().trimmed();
    QString vaiTro = chonVaiTro->currentData().toString();

    if (tenDangNhap.isEmpty() || matKhau.isEmpty()) {
        nhanThongBao->setText("❌ Tên đăng nhập và mật khẩu không được để trống!");
        nhanThongBao->show();
        return;
    }

    User* nguoiDungMoi = nullptr;
    if (vaiTro == "admin") {
        nguoiDungMoi = new Admin(tenDangNhap.toStdString(), matKhau.toStdString());
    } else {
        nguoiDungMoi = new Librarian(tenDangNhap.toStdString(), matKhau.toStdString());
    }

    if (quanLyThuVien.addUser(nguoiDungMoi)) {
        nhanThongBao->setText("✓ Thêm tài khoản thành công!");
        nhanThongBao->setStyleSheet("color: #16A34A; font-size: 12px; font-weight: bold;");
        nhanThongBao->show();

        nhapTenDangNhap->clear();
        nhapMatKhau->clear();
        chonVaiTro->setCurrentIndex(0);

        lamMoiBang();
    } else {
        nhanThongBao->setText("❌ Tên đăng nhập đã tồn tại!");
        nhanThongBao->setStyleSheet("color: #DC2626; font-size: 12px; font-weight: bold;");
        nhanThongBao->show();
        delete nguoiDungMoi;
    }
}

void QuanLyTaiKhoan::chonHangBang(int hang, int cot) {
    Q_UNUSED(cot);
    hangHienTaiDuocChon = hang;

    // Lấy tên đăng nhập của hàng được chọn
    QString tenDangNhap = bangTaiKhoan->item(hang, 1)->text();

    // Nếu là tài khoản admin cứng thì khóa nút, ngược lại thì mở
    if (tenDangNhap.toLower() == "admin") {
        nutXoa->setEnabled(false);
        nutSua->setEnabled(false);
    } else {
        nutXoa->setEnabled(true);
        nutSua->setEnabled(true);
    }
}

void QuanLyTaiKhoan::xoaTaiKhoan() {
    if (hangHienTaiDuocChon == -1) {
        QMessageBox::warning(this, "Lỗi", "Vui lòng chọn tài khoản để xóa!");
        return;
    }

    QString tenDangNhap = bangTaiKhoan->item(hangHienTaiDuocChon, 1)->text();
    
    if (tenDangNhap.toLower() == "admin") {
        QMessageBox::critical(this, "Từ chối", "Đây là tài khoản quản trị hệ thống gốc. Bạn không có quyền xóa!");
        return;
    }

    QMessageBox::StandardButton traDoi = QMessageBox::question(
        this,
        "Xác nhận xóa",
        "Bạn có chắc muốn xóa tài khoản: " + tenDangNhap + "?",
        QMessageBox::Yes | QMessageBox::No
    );

    if (traDoi == QMessageBox::Yes) {
        if (quanLyThuVien.deleteUser(tenDangNhap.toStdString())) {
            QMessageBox::information(this, "Thành công", "Đã xóa tài khoản thành công!");
            lamMoiBang();
            nutXoa->setEnabled(false);
            nutSua->setEnabled(false);
            hangHienTaiDuocChon = -1;
        } else {
            QMessageBox::critical(this, "Lỗi", "Không thể xóa tài khoản!");
        }
    }
}

void QuanLyTaiKhoan::suaTaiKhoan() {
    if (hangHienTaiDuocChon == -1) {
        QMessageBox::warning(this, "Lỗi", "Vui lòng chọn tài khoản để sửa!");
        return;
    }

    tenTaiKhoanDangSua = bangTaiKhoan->item(hangHienTaiDuocChon, 1)->text();
    QString vaiTroHienTai = bangTaiKhoan->item(hangHienTaiDuocChon, 2)->text();

    if (tenTaiKhoanDangSua.toLower() == "admin") {
        QMessageBox::critical(this, "Từ chối", "Đây là tài khoản quản trị hệ thống gốc. Bạn không có quyền chỉnh sửa!");
        return;
    }
    
    nhanTenTaiKhoanSua->setText("Sửa tài khoản: " + tenTaiKhoanDangSua);
    nhapTenDangNhapSua->setText(tenTaiKhoanDangSua);
    nhapMatKhauSua->clear();

    if (vaiTroHienTai.contains("Admin")) {
        chonVaiTroSua->setCurrentIndex(1);
    } else {
        chonVaiTroSua->setCurrentIndex(0);
    }

    stackedWidget->setCurrentWidget(viewSua);
}

void QuanLyTaiKhoan::luuSuaDoiTaiKhoan() {
    QString matKhauMoi = nhapMatKhauSua->text().trimmed();
    QString vaiTroMoi = chonVaiTroSua->currentData().toString();

    if (quanLyThuVien.updateUser(tenTaiKhoanDangSua.toStdString(), matKhauMoi.toStdString(), vaiTroMoi.toStdString())) {
        QMessageBox::information(this, "Thành công", "Đã cập nhật tài khoản thành công!");
        lamMoiBang();
        huyBoSuaDoiTaiKhoan();
    } else {
        QMessageBox::critical(this, "Lỗi", "Không thể cập nhật tài khoản!");
    }
}

void QuanLyTaiKhoan::huyBoSuaDoiTaiKhoan() {
    tenTaiKhoanDangSua = "";
    nhapMatKhauSua->clear();
    stackedWidget->setCurrentWidget(viewChinh);
}

void QuanLyTaiKhoan::lamMoiBang() {
    bangTaiKhoan->clearSelection();
    hangHienTaiDuocChon = -1;
    nutXoa->setEnabled(false);
    nutSua->setEnabled(false);
    hienThiBangTaiKhoan();
}
