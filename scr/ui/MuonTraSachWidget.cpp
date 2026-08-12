#include "ui/MuonTraSachWidget.h"
#include "storage/DataManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QFileDialog>
#include <QPrinter>
#include <QTextDocument>
#include <QDate>

MuonTraSachWidget::MuonTraSachWidget(LibraryManager& manager, QWidget* cha)
    : QWidget(cha), quanLy(manager) {
    thietLapGiaoDien();
    lamMoiBangSachMuon();
}

MuonTraSachWidget::~MuonTraSachWidget() {
}

void MuonTraSachWidget::update() {
    lamMoiBangSachMuon(oTimSachMuon ? oTimSachMuon->text() : "");
}

QString MuonTraSachWidget::styleNut(const QString& mauChinh) {
    return QString(
        "QPushButton { background-color: %1; color: white; border: none; border-radius: 8px; "
        "padding: 10px 18px; font-weight: bold; font-size: 13px; }"
        "QPushButton:hover { opacity: 0.9; }"
        "QPushButton:pressed { opacity: 0.8; }"
    ).arg(mauChinh);
}

QString MuonTraSachWidget::styleONhap() {
    return "QLineEdit { border: 1.5px solid #cfd8dc; border-radius: 6px; padding: 8px 12px; "
           "font-size: 13px; background: white; }"
           "QLineEdit:focus { border-color: #1565c0; }";
}

QString MuonTraSachWidget::styleDateEdit() {
    return "QDateEdit { border: 1.5px solid #cfd8dc; border-radius: 6px; padding: 6px 10px; "
           "font-size: 13px; background: white; }"
           "QDateEdit:focus { border-color: #1565c0; }";
}

QString MuonTraSachWidget::styleTable() {
    return "QTableWidget { border: 1px solid #e0e0e0; border-radius: 8px; gridline-color: #f0f0f0; background: white; }"
           "QHeaderView::section { background: #f5f5f5; padding: 8px; font-weight: bold; border: none; color: #37474f; }";
}

QString MuonTraSachWidget::styleScroll() {
    return "QScrollArea { border: none; background: transparent; }";
}

void MuonTraSachWidget::thietLapGiaoDien() {
    setStyleSheet("background: #f8faff;");

    QVBoxLayout* boCuc = new QVBoxLayout(this);
    boCuc->setContentsMargins(24, 24, 24, 24);
    boCuc->setSpacing(10);

    nhanTieuTrang = new QLabel("📥  Mượn Sách", this);
    nhanTieuTrang->setStyleSheet("font-size: 22px; font-weight: bold; color: #1a237e;");
    boCuc->addWidget(nhanTieuTrang);

    nhanMoTaTrang = new QLabel("Quản lý lượt mượn & trả sách của độc giả", this);
    nhanMoTaTrang->setStyleSheet("font-size: 13px; color: #78909c;");
    boCuc->addWidget(nhanMoTaTrang);

    QHBoxLayout* layoutTab = new QHBoxLayout();
    QPushButton* btnTabMuon = new QPushButton("📖 Tab Mượn Sách", this);
    QPushButton* btnTabTra = new QPushButton("🔄 Tab Trả Sách", this);
    btnTabMuon->setStyleSheet(styleNut("#1565c0"));
    btnTabTra->setStyleSheet(styleNut("#00897b"));

    layoutTab->addWidget(btnTabMuon);
    layoutTab->addWidget(btnTabTra);
    layoutTab->addStretch();
    boCuc->addLayout(layoutTab);

    vungNoi = new QStackedWidget(this);
    vungNoi->addWidget(taoTabMuon());
    vungNoi->addWidget(taoTabTra());
    boCuc->addWidget(vungNoi, 1);

    connect(btnTabMuon, &QPushButton::clicked, this, &MuonTraSachWidget::chuyenTabMuon);
    connect(btnTabTra, &QPushButton::clicked, this, &MuonTraSachWidget::chuyenTabTra);
}

QWidget* MuonTraSachWidget::boLayoutForm(QWidget* khungForm) {
    QVBoxLayout* boCucKhung = new QVBoxLayout(khungForm);
    boCucKhung->setContentsMargins(0, 0, 0, 0);
    QScrollArea* cuonForm = new QScrollArea();
    cuonForm->setWidgetResizable(true);
    cuonForm->setStyleSheet(styleScroll());
    boCucKhung->addWidget(cuonForm);

    QWidget* noiDungForm = new QWidget();
    cuonForm->setWidget(noiDungForm);
    return noiDungForm;
}

QWidget* MuonTraSachWidget::taoTabMuon() {
    QWidget* trang = new QWidget();
    QHBoxLayout* boCucNgang = new QHBoxLayout(trang);
    boCucNgang->setSpacing(16);

    // Left side: Book search & selection table
    QWidget* khungBang = new QWidget();
    khungBang->setStyleSheet("background: white; border-radius: 12px;");
    QVBoxLayout* lt = new QVBoxLayout(khungBang);
    lt->setContentsMargins(16, 16, 16, 16);

    oTimSachMuon = new QLineEdit();
    oTimSachMuon->setPlaceholderText("🔍 Tìm theo Tên, Tác giả, Thể loại, Mã sách, Mô tả...");
    oTimSachMuon->setStyleSheet(styleONhap());
    lt->addWidget(oTimSachMuon);

    bangSachMuon = new QTableWidget();
    bangSachMuon->setColumnCount(4);
    bangSachMuon->setHorizontalHeaderLabels({"Mã Sách", "Tên Sách", "Tác Giả", "Còn Lại"});
    bangSachMuon->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    bangSachMuon->setSelectionBehavior(QAbstractItemView::SelectRows);
    bangSachMuon->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bangSachMuon->setStyleSheet(styleTable());
    lt->addWidget(bangSachMuon);

    btnThemSachMuon = new QPushButton("➕ Thêm Sách Vào Danh Sách Mượn (Tối đa 3 cuốn)");
    btnThemSachMuon->setStyleSheet(styleNut("#27ae60"));
    lt->addWidget(btnThemSachMuon);

    boCucNgang->addWidget(khungBang, 3);

    // Right side: Borrower info, dates, selected books list, deposit fee, confirm button
    QWidget* khungForm = new QWidget();
    khungForm->setStyleSheet("background: white; border-radius: 12px;");
    khungForm->setMinimumWidth(340);
    QWidget* noiDung = boLayoutForm(khungForm);
    QVBoxLayout* ltForm = new QVBoxLayout(noiDung);
    ltForm->setContentsMargins(16, 16, 16, 16);
    ltForm->setSpacing(8);

    auto addLbl = [&](const QString& t) {
        QLabel* l = new QLabel(t); l->setStyleSheet("font-size: 11px; font-weight: bold; color: #78909c;");
        ltForm->addWidget(l);
    };

    addLbl("HỌ TÊN ĐỘC GIẢ"); oTenNguoiMuon = new QLineEdit(); oTenNguoiMuon->setStyleSheet(styleONhap()); ltForm->addWidget(oTenNguoiMuon);
    addLbl("SỐ ĐIỆN THOẠI"); oSoDienThoaiMuon = new QLineEdit(); oSoDienThoaiMuon->setStyleSheet(styleONhap()); ltForm->addWidget(oSoDienThoaiMuon);
    addLbl("ĐỊA CHỈ"); oDiaChiMuon = new QLineEdit(); oDiaChiMuon->setStyleSheet(styleONhap()); ltForm->addWidget(oDiaChiMuon);

    addLbl("NGÀY MƯỢN");
    oNgayMuon = new QDateEdit(QDate::currentDate());
    oNgayMuon->setDisplayFormat("yyyy-MM-dd");
    oNgayMuon->setCalendarPopup(true);
    oNgayMuon->setStyleSheet(styleDateEdit());
    ltForm->addWidget(oNgayMuon);

    addLbl("HẠN TRẢ (TỐI ĐA 30 NGÀY)");
    oHanTraMuon = new QDateEdit(QDate::currentDate().addDays(30));
    oHanTraMuon->setDisplayFormat("yyyy-MM-dd");
    oHanTraMuon->setCalendarPopup(true);
    oHanTraMuon->setDateRange(QDate::currentDate(), QDate::currentDate().addDays(30));
    oHanTraMuon->setStyleSheet(styleDateEdit());
    ltForm->addWidget(oHanTraMuon);

    // Auto-update return date (max 30 days) when borrow date changes
    connect(oNgayMuon, &QDateEdit::dateChanged, [this](const QDate& newDate) {
        oHanTraMuon->setDateRange(newDate, newDate.addDays(30));
        oHanTraMuon->setDate(newDate.addDays(30));
    });

    addLbl("DANH SÁCH SÁCH MƯỢN (TỐI ĐA 3 CUỐN)");
    bangDanhSachMuonChon = new QTableWidget();
    bangDanhSachMuonChon->setColumnCount(3);
    bangDanhSachMuonChon->setHorizontalHeaderLabels({"Mã Sách", "Tên Sách", "Đặt Cọc"});
    bangDanhSachMuonChon->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    bangDanhSachMuonChon->setSelectionBehavior(QAbstractItemView::SelectRows);
    bangDanhSachMuonChon->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bangDanhSachMuonChon->setFixedHeight(120);
    bangDanhSachMuonChon->setStyleSheet(styleTable());
    ltForm->addWidget(bangDanhSachMuonChon);

    btnXoaSachMuon = new QPushButton("🗑 Xóa Khỏi Danh Sách");
    btnXoaSachMuon->setStyleSheet(styleNut("#e74c3c"));
    ltForm->addWidget(btnXoaSachMuon);

    lblTongTienCoc = new QLabel("Phí đặt cọc: 0 VNĐ (100.000 VNĐ / cuốn)");
    lblTongTienCoc->setStyleSheet("font-size: 13px; font-weight: bold; color: #c0392b; padding: 4px 0px;");
    ltForm->addWidget(lblTongTienCoc);

    nutMuon = new QPushButton("✅ Xác Nhận Mượn & Xuất PDF");
    nutMuon->setStyleSheet(styleNut("#1565c0"));
    ltForm->addWidget(nutMuon);
    ltForm->addStretch();
    boCucNgang->addWidget(khungForm, 1);

    connect(oTimSachMuon, &QLineEdit::textChanged, this, &MuonTraSachWidget::lamMoiBangSachMuon);

    // Add selected book to cart button
    connect(btnThemSachMuon, &QPushButton::clicked, [this]() {
        int r = bangSachMuon->currentRow();
        if (r < 0) {
            QMessageBox::warning(this, "Thông báo", "Vui lòng chọn một cuốn sách từ bảng bên trái!");
            return;
        }
        if (bangDanhSachMuonChon->rowCount() >= 3) {
            QMessageBox::warning(this, "Giới hạn mượn", "Chỉ được mượn tối đa 3 cuốn sách trong một lần!");
            return;
        }

        QString maS = bangSachMuon->item(r, 0)->text();
        QString tenS = bangSachMuon->item(r, 1)->text();

        // Check duplicates in selected list
        for (int i = 0; i < bangDanhSachMuonChon->rowCount(); ++i) {
            if (bangDanhSachMuonChon->item(i, 0)->text() == maS) {
                QMessageBox::warning(this, "Thông báo", "Cuốn sách này đã có trong danh sách mượn!");
                return;
            }
        }

        int count = bangDanhSachMuonChon->rowCount();
        bangDanhSachMuonChon->insertRow(count);
        bangDanhSachMuonChon->setItem(count, 0, new QTableWidgetItem(maS));
        bangDanhSachMuonChon->setItem(count, 1, new QTableWidgetItem(tenS));
        bangDanhSachMuonChon->setItem(count, 2, new QTableWidgetItem("100.000 VNĐ"));

        int numBooks = bangDanhSachMuonChon->rowCount();
        lblTongTienCoc->setText(QString("Phí đặt cọc: %1 VNĐ (%2 cuốn)").arg(numBooks * 100000).arg(numBooks));
    });

    // Remove selected book from cart button
    connect(btnXoaSachMuon, &QPushButton::clicked, [this]() {
        int r = bangDanhSachMuonChon->currentRow();
        if (r >= 0) {
            bangDanhSachMuonChon->removeRow(r);
            int numBooks = bangDanhSachMuonChon->rowCount();
            lblTongTienCoc->setText(QString("Phí đặt cọc: %1 VNĐ (%2 cuốn)").arg(numBooks * 100000).arg(numBooks));
        } else {
            QMessageBox::warning(this, "Thông báo", "Vui lòng chọn cuốn sách cần xóa khỏi danh sách mượn!");
        }
    });

    // Confirm borrow button
    connect(nutMuon, &QPushButton::clicked, [this]() {
        int numBooks = bangDanhSachMuonChon->rowCount();
        if (numBooks == 0) {
            QMessageBox::warning(this, "Thông báo", "Vui lòng chọn ít nhất 1 cuốn sách để mượn (Tối đa 3 cuốn)!");
            return;
        }
        if (numBooks > 3) {
            QMessageBox::warning(this, "Giới hạn mượn", "Chỉ được mượn tối đa 3 cuốn sách trong 1 lần!");
            return;
        }

        QString tenD = oTenNguoiMuon->text().trimmed();
        QString sdt = oSoDienThoaiMuon->text().trimmed();
        QString dc = oDiaChiMuon->text().trimmed();
        QString nm = oNgayMuon->date().toString("yyyy-MM-dd");
        QString ht = oHanTraMuon->date().toString("yyyy-MM-dd");

        if (tenD.isEmpty() || sdt.isEmpty()) {
            QMessageBox::warning(this, "Thông báo", "Vui lòng nhập đầy đủ Họ tên và Số điện thoại độc giả!");
            return;
        }

        // Add borrower if new
        auto& borrowers = quanLy.getBorrowers();
        bool daTonTai = false;
        for (const auto& b : borrowers) {
            if (b.getPhone() == sdt.toStdString()) { daTonTai = true; break; }
        }
        if (!daTonTai) {
            Borrower newB(tenD.toStdString(), "", sdt.toStdString(), dc.toStdString());
            quanLy.addBorrower(newB);
        }

        // Borrow each selected book
        QList<QPair<QString, QString>> listSachMuon;
        for (int i = 0; i < numBooks; ++i) {
            QString maS = bangDanhSachMuonChon->item(i, 0)->text();
            QString tenS = bangDanhSachMuonChon->item(i, 1)->text();
            
            std::string thongBaoLoi;
            bool ok = quanLy.borrowBook(maS.toStdString(), sdt.toStdString(),
                                         Date::parseDate(nm.toStdString()),
                                         Date::parseDate(ht.toStdString()), thongBaoLoi);
            if (!ok) {
                QMessageBox::warning(this, "Lỗi mượn sách", QString("Lỗi đối với sách %1 (%2):\n%3")
                                      .arg(tenS).arg(maS).arg(QString::fromStdString(thongBaoLoi)));
                return;
            }
            listSachMuon.append(qMakePair(maS, tenS));
        }

        double tongDatCoc = numBooks * 100000.0;
        xuatPhieuMuonPDF(tenD, sdt, dc, listSachMuon, nm, ht, tongDatCoc);

        QMessageBox::information(this, "Thành công",
            QString("Đã mượn thành công %1 cuốn sách!\nTổng phí đặt cọc: %2 VNĐ\nĐã xuất phiếu mượn PDF.")
            .arg(numBooks).arg(tongDatCoc, 0, 'f', 0));

        bangDanhSachMuonChon->setRowCount(0);
        oTenNguoiMuon->clear();
        oSoDienThoaiMuon->clear();
        oDiaChiMuon->clear();
        oNgayMuon->setDate(QDate::currentDate());
        oHanTraMuon->setDate(QDate::currentDate().addDays(30));
        lblTongTienCoc->setText("Phí đặt cọc: 0 VNĐ (100.000 VNĐ / cuốn)");

        lamMoiBangSachMuon(oTimSachMuon->text());
    });

    return trang;
}

QWidget* MuonTraSachWidget::taoTabTra() {
    QWidget* trang = new QWidget();
    QHBoxLayout* boCucNgang = new QHBoxLayout(trang);
    boCucNgang->setSpacing(16);

    QWidget* khungTrai = new QWidget();
    khungTrai->setStyleSheet("background: white; border-radius: 12px;");
    khungTrai->setMinimumWidth(320);
    QWidget* noiDungTrai = boLayoutForm(khungTrai);
    QVBoxLayout* ltTrai = new QVBoxLayout(noiDungTrai);
    ltTrai->setContentsMargins(16, 16, 16, 16);
    ltTrai->setSpacing(8);

    auto addLbl = [&](const QString& t) {
        QLabel* l = new QLabel(t); l->setStyleSheet("font-size: 11px; font-weight: bold; color: #78909c;");
        ltTrai->addWidget(l);
    };

    addLbl("TÌM KIẾM ĐỘC GIẢ (TÊN HOẶC SĐT)");
    txtTimDocGiaTra = new QLineEdit();
    txtTimDocGiaTra->setPlaceholderText("🔍 Gõ Họ tên hoặc SĐT (không cần dấu)...");
    txtTimDocGiaTra->setStyleSheet(styleONhap());
    ltTrai->addWidget(txtTimDocGiaTra);

    addLbl("HỌ VÀ TÊN ĐỘC GIẢ"); txtHoTenTra = new QLineEdit(); txtHoTenTra->setReadOnly(true); txtHoTenTra->setStyleSheet(styleONhap()); ltTrai->addWidget(txtHoTenTra);
    addLbl("SỐ ĐIỆN THOẠI"); txtSdtTra = new QLineEdit(); txtSdtTra->setReadOnly(true); txtSdtTra->setStyleSheet(styleONhap()); ltTrai->addWidget(txtSdtTra);
    addLbl("ĐỊA CHỈ"); txtDiaChiTra = new QLineEdit(); txtDiaChiTra->setReadOnly(true); txtDiaChiTra->setStyleSheet(styleONhap()); ltTrai->addWidget(txtDiaChiTra);

    ltTrai->addStretch();
    boCucNgang->addWidget(khungTrai, 1);

    QWidget* khungPhai = new QWidget();
    khungPhai->setStyleSheet("background: white; border-radius: 12px;");
    QVBoxLayout* ltPhai = new QVBoxLayout(khungPhai);
    ltPhai->setContentsMargins(16, 16, 16, 16);

    QLabel* lblTitle = new QLabel("<b>Danh sách Sách chưa trả</b>");
    lblTitle->setStyleSheet("color: #37474f; font-size: 14px;");
    ltPhai->addWidget(lblTitle);

    bangSachDangMuon = new QTableWidget();
    bangSachDangMuon->setColumnCount(6);
    bangSachDangMuon->setHorizontalHeaderLabels({"Mã Sách", "Tên Sách", "Họ Tên Độc Giả", "SĐT", "Ngày Mượn", "Hạn Trả"});
    bangSachDangMuon->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    bangSachDangMuon->setSelectionBehavior(QAbstractItemView::SelectRows);
    bangSachDangMuon->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bangSachDangMuon->setStyleSheet(styleTable());
    ltPhai->addWidget(bangSachDangMuon);

    btnXacNhanTra = new QPushButton("🔄 Xác Nhận Trả Sách & Xuất PDF");
    btnXacNhanTra->setStyleSheet(styleNut("#e67e22"));
    ltPhai->addWidget(btnXacNhanTra);

    boCucNgang->addWidget(khungPhai, 3);

    connect(txtTimDocGiaTra, &QLineEdit::textChanged, this, &MuonTraSachWidget::timKiemDocGiaVaLoadSachTra);

    connect(bangSachDangMuon, &QTableWidget::cellClicked, [this](int r, int) {
        if (r >= 0 && r < bangSachDangMuon->rowCount()) {
            txtHoTenTra->setText(bangSachDangMuon->item(r, 2) ? bangSachDangMuon->item(r, 2)->text() : "");
            txtSdtTra->setText(bangSachDangMuon->item(r, 3) ? bangSachDangMuon->item(r, 3)->text() : "");
            std::string phone = txtSdtTra->text().toStdString();
            for (const auto& b : DataManager::getInstance()->getBorrowers()) {
                if (b.getPhone() == phone) {
                    txtDiaChiTra->setText(QString::fromStdString(b.getAddress()));
                    break;
                }
            }
        }
    });

    connect(btnXacNhanTra, &QPushButton::clicked, [this]() {
        int r = bangSachDangMuon->currentRow();
        if (r < 0) {
            QMessageBox::warning(this, "Thông báo", "Vui lòng chọn cuốn sách cần trả từ bảng bên phải!");
            return;
        }

        QTableWidgetItem* itMaSach = bangSachDangMuon->item(r, 0);
        QTableWidgetItem* itTenSach = bangSachDangMuon->item(r, 1);
        QTableWidgetItem* itTenD = bangSachDangMuon->item(r, 2);
        QTableWidgetItem* itSdt = bangSachDangMuon->item(r, 3);
        QTableWidgetItem* itNgayMuon = bangSachDangMuon->item(r, 4);
        QTableWidgetItem* itHanTra = bangSachDangMuon->item(r, 5);

        if (!itMaSach || !itNgayMuon || !itHanTra || !itSdt) {
            QMessageBox::warning(this, "Thông báo", "Dữ liệu dòng đã chọn không hợp lệ!");
            return;
        }

        QString maSach = itMaSach->text();
        QString tenSach = itTenSach ? itTenSach->text() : "Sách thư viện";
        QString sdt = itSdt->text();
        QString tenD = itTenD ? itTenD->text() : "";
        QString ngayMuon = itNgayMuon->text();
        QString hanTra = itHanTra->text();
        QString ngayThucTra = QDate::currentDate().toString("yyyy-MM-dd");

        QString dc = txtDiaChiTra->text().trimmed();

        double tienPhat = 0.0;
        std::string thongBaoLoi;
        bool ok = quanLy.returnBook(maSach.toStdString(), sdt.toStdString(),
                                     Date::parseDate(ngayThucTra.toStdString()),
                                     tienPhat, thongBaoLoi);
        if (!ok) {
            QMessageBox::warning(this, "Lỗi", QString::fromStdString(thongBaoLoi));
            return;
        }

        QDate ngayHanTraQ = QDate::fromString(hanTra, "d/M/yyyy");
        if (!ngayHanTraQ.isValid()) ngayHanTraQ = QDate::fromString(hanTra, "yyyy-MM-dd");
        QDate ngayThucTraQ = QDate::currentDate();
        int soNgayTre = ngayHanTraQ.isValid() ? ngayHanTraQ.daysTo(ngayThucTraQ) : 0;
        if (soNgayTre < 0) soNgayTre = 0;

        xuatPhieuTraPDF(tenD, sdt, dc, maSach, tenSach, ngayMuon, hanTra, ngayThucTra, soNgayTre, tienPhat);

        QString thongBaoThanhCong = "Đã xác nhận trả sách và cập nhật hệ thống!";
        if (tienPhat > 0) {
            thongBaoThanhCong += QString("\nTrễ %1 ngày - Tiền phạt: %2 VND")
                                      .arg(soNgayTre).arg(tienPhat, 0, 'f', 0);
        }
        QMessageBox::information(this, "Thành công", thongBaoThanhCong);

        txtHoTenTra->clear();
        txtSdtTra->clear();
        txtDiaChiTra->clear();
        timKiemDocGiaVaLoadSachTra();
    });

    return trang;
}

void MuonTraSachWidget::chuyenTabMuon() { vungNoi->setCurrentIndex(0); nhanTieuTrang->setText("📥  Mượn Sách"); }
void MuonTraSachWidget::chuyenTabTra() { vungNoi->setCurrentIndex(1); nhanTieuTrang->setText("📤  Trả Sách"); timKiemDocGiaVaLoadSachTra(); }

void MuonTraSachWidget::lamMoiBangSachMuon(const QString& tuKhoa) {
    bangSachMuon->setRowCount(0);
    auto books = tuKhoa.isEmpty() ? quanLy.getBooks() : quanLy.searchBooks(tuKhoa.toStdString());
    for (auto& bk : books) {
        if (!bk.isAvailable()) continue;
        int row = bangSachMuon->rowCount();
        bangSachMuon->insertRow(row);
        bangSachMuon->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(bk.getId())));
        bangSachMuon->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(bk.getTitle())));
        bangSachMuon->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(bk.getAuthor())));
        bangSachMuon->setItem(row, 3, new QTableWidgetItem(QString::number(bk.getAvailable())));
    }
}

void MuonTraSachWidget::timKiemDocGiaVaLoadSachTra() {
    QString keyword = txtTimDocGiaTra ? txtTimDocGiaTra->text().trimmed() : "";
    bangSachDangMuon->setRowCount(0);

    auto& borrowers = DataManager::getInstance()->getBorrowers();

    for (const auto& b : borrowers) {
        bool match = keyword.isEmpty() ||
                     Helpers::containsNormalized(b.getName(), keyword.toStdString()) ||
                     Helpers::containsNormalized(b.getPhone(), keyword.toStdString());

        if (match) {
            for (const auto& info : b.getBorrowingHistory()) {
                if (!info.isReturned()) {
                    int r = bangSachDangMuon->rowCount();
                    bangSachDangMuon->insertRow(r);

                    QString tenSach = "Sách thư viện";
                    for (const auto& bk : quanLy.getBooks()) {
                        if (bk.getId() == info.bookId) {
                            tenSach = QString::fromStdString(bk.getTitle());
                            break;
                        }
                    }

                    bangSachDangMuon->setItem(r, 0, new QTableWidgetItem(QString::fromStdString(info.bookId)));
                    bangSachDangMuon->setItem(r, 1, new QTableWidgetItem(tenSach));
                    bangSachDangMuon->setItem(r, 2, new QTableWidgetItem(QString::fromStdString(b.getName())));
                    bangSachDangMuon->setItem(r, 3, new QTableWidgetItem(QString::fromStdString(b.getPhone())));
                    bangSachDangMuon->setItem(r, 4, new QTableWidgetItem(QString::fromStdString(info.borrowDate.toString())));
                    bangSachDangMuon->setItem(r, 5, new QTableWidgetItem(QString::fromStdString(info.dueDate.toString())));
                }
            }
        }
    }
}

void MuonTraSachWidget::xuatPhieuMuonPDF(const QString& name, const QString& phone,
                                        const QString& address, const QList<QPair<QString, QString>>& listSach,
                                        const QString& borrowDate, const QString& dueDate, double tongDatCoc) {

    QString firstId = listSach.isEmpty() ? "000" : listSach.first().first;
    QString fileName = QFileDialog::getSaveFileName(
        this, "Lưu Phiếu Mượn PDF", "PhieuMuon_" + firstId + ".pdf",
        "PDF Files (*.pdf)", nullptr, QFileDialog::DontUseNativeDialog);
    if (fileName.isEmpty()) return;
    if (!fileName.endsWith(".pdf", Qt::CaseInsensitive)) fileName += ".pdf";

    QString soPhieu = QString("PM-%1-%2").arg(firstId).arg(QDate::currentDate().toString("yyyyMMdd"));
    QString ngayLap = QDate::currentDate().toString("dd/MM/yyyy");

    QString tableSachRows;
    int stt = 1;
    for (const auto& item : listSach) {
        tableSachRows += QString(
            "<tr>"
            "  <td style='border-bottom:1px solid #E2E8F0;padding:8px;text-align:center;'>%1</td>"
            "  <td style='border-bottom:1px solid #E2E8F0;padding:8px;font-weight:bold;color:#1E3A8A;'>%2</td>"
            "  <td style='border-bottom:1px solid #E2E8F0;padding:8px;color:#0F172A;'>%3</td>"
            "  <td style='border-bottom:1px solid #E2E8F0;padding:8px;text-align:right;font-weight:bold;color:#15803D;'>100,000 VND</td>"
            "</tr>"
        ).arg(stt++).arg(item.first).arg(item.second);
    }

    try {
        QPrinter printer(QPrinter::HighResolution);
        printer.setOutputFormat(QPrinter::PdfFormat);
        printer.setOutputFileName(fileName);
        printer.setPageSize(QPageSize(QPageSize::A4));
        printer.setPageMargins(QMarginsF(15, 15, 15, 15), QPageLayout::Millimeter);

        QTextDocument doc;
        doc.setPageSize(printer.pageRect(QPrinter::Point).size());
        doc.setHtml(QString(
            "<html><body style='font-family:Arial,sans-serif;font-size:13px;color:#1E293B;margin:0;padding:0;'>"
            "<div style='border:2px solid #1E3A8A;padding:20px;border-radius:8px;'>"
            "<div style='border:1px solid #CBD5E1;padding:20px;border-radius:6px;background-color:#FFFFFF;'>"

            // Header
            "<table style='width:100%;margin-bottom:18px;border-bottom:2px solid #1E3A8A;padding-bottom:10px;'>"
            "  <tr>"
            "    <td style='vertical-align:top;'>"
            "      <div style='font-size:14px;font-weight:bold;color:#1E3A8A;text-transform:uppercase;'>TRUNG TÂM THƯ VIỆN QUỐC GIA</div>"
            "      <div style='font-size:11px;color:#64748B;'>Hệ Thống Quản Lý Thư Viện Tự Động</div>"
            "    </td>"
            "    <td style='text-align:right;vertical-align:top;font-size:12px;color:#475569;'>"
            "      <div>Số phiếu: <b style='color:#1E3A8A;'>%6</b></div>"
            "      <div>Ngày lập: <b>%7</b></div>"
            "    </td>"
            "  </tr>"
            "</table>"

            // Title
            "<div style='text-align:center;margin-bottom:20px;'>"
            "  <div style='font-size:20px;font-weight:bold;color:#1E3A8A;text-transform:uppercase;letter-spacing:1px;'>PHIẾU MƯỢN SÁCH & ĐẶT CỌC</div>"
            "</div>"

            // Section 1
            "<div style='font-size:12px;font-weight:bold;color:#1E3A8A;text-transform:uppercase;border-bottom:1px solid #93C5FD;padding-bottom:4px;margin-bottom:10px;'>I. THÔNG TIN ĐỘC GIẢ</div>"
            "<table style='width:100%;border-collapse:collapse;margin-bottom:16px;font-size:13px;'>"
            "  <tr><td style='width:22%;padding:5px 0;color:#475569;'>Họ và tên:</td>"
            "      <td style='font-weight:bold;color:#0F172A;padding:5px 8px;border-bottom:1px dashed #CBD5E1;'>%1</td>"
            "      <td style='width:22%;padding:5px 0 5px 16px;color:#475569;'>Số điện thoại:</td>"
            "      <td style='font-weight:bold;color:#0F172A;padding:5px 8px;border-bottom:1px dashed #CBD5E1;'>%2</td></tr>"
            "  <tr><td style='padding:5px 0;color:#475569;'>Địa chỉ:</td>"
            "      <td colspan='3' style='color:#0F172A;padding:5px 8px;border-bottom:1px dashed #CBD5E1;'>%3</td></tr>"
            "  <tr><td style='padding:5px 0;color:#475569;'>Ngày mượn:</td>"
            "      <td style='font-weight:bold;color:#0F172A;padding:5px 8px;border-bottom:1px dashed #CBD5E1;'>%4</td>"
            "      <td style='padding:5px 0 5px 16px;color:#475569;'>Hạn trả (Max 30 ngày):</td>"
            "      <td style='font-weight:bold;color:#B91C1C;padding:5px 8px;border-bottom:1px dashed #CBD5E1;'>%5</td></tr>"
            "</table>"

            // Section 2
            "<div style='font-size:12px;font-weight:bold;color:#1E3A8A;text-transform:uppercase;border-bottom:1px solid #93C5FD;padding-bottom:4px;margin-bottom:10px;'>II. DANH SÁCH SÁCH MƯỢN & PHÍ ĐẶT CỌC</div>"
            "<table style='width:100%;border-collapse:collapse;margin-bottom:12px;font-size:12.5px;'>"
            "  <thead>"
            "    <tr style='background-color:#1E3A8A;color:#FFFFFF;'>"
            "      <th style='padding:8px;width:10%%;text-align:center;'>STT</th>"
            "      <th style='padding:8px;width:25%%;text-align:left;'>Mã Sách</th>"
            "      <th style='padding:8px;text-align:left;'>Tên Sách</th>"
            "      <th style='padding:8px;width:25%%;text-align:right;'>Phí Đặt Cọc</th>"
            "    </tr>"
            "  </thead>"
            "  <tbody>%8</tbody>"
            "</table>"
            "<div style='text-align:right;font-size:14px;font-weight:bold;color:#1E3A8A;margin-bottom:16px;padding:8px 12px;background-color:#EFF6FF;border-radius:6px;'>"
            "  TỔNG PHÍ ĐẶT CỌC TẠM THU: <span style='color:#B91C1C;'>%9 VND</span>"
            "</div>"

            // Note Box
            "<div style='border:1px solid #FCA5A5;background-color:#FEF2F2;border-radius:6px;padding:10px 14px;margin-bottom:20px;font-size:12px;color:#991B1B;'>"
            "  <b>📌 ĐIỀU KHOẢN & CAM KẾT:</b><br/>"
            "  1. Độc giả cam kết giữ gìn sách nguyên vẹn, không gạch xóa hay làm hư hỏng.<br/>"
            "  2. Hạn trả tối đa là <b>30 ngày</b> kể từ ngày mượn.<br/>"
            "  3. Mức phí phạt trả trễ hạn: <b>30,000 VND / ngày / cuốn</b> (sẽ khấu trừ khi thanh lý phiếu trả)."
            "</div>"

            // Signatures
            "<table style='width:100%;font-size:13px;margin-top:24px;'>"
            "  <tr>"
            "    <td style='width:50%;text-align:center;vertical-align:top;'>"
            "      <b>ĐỘC GIẢ MƯỢN SÁCH</b><br/>"
            "      <i style='font-size:11px;color:#64748B;'>(Ký và ghi rõ họ tên)</i><br/><br/><br/><br/>"
            "      <b>%1</b>"
            "    </td>"
            "    <td style='width:50%;text-align:center;vertical-align:top;'>"
            "      <b>THỦ THƯ LẬP PHIẾU</b><br/>"
            "      <i style='font-size:11px;color:#64748B;'>(Ký và ghi rõ họ tên)</i><br/><br/><br/><br/>"
            "      <b>Quản Trị Viên</b>"
            "    </td>"
            "  </tr>"
            "</table>"

            "</div></div></body></html>"
        ).arg(name, phone, address, borrowDate, dueDate, soPhieu, ngayLap, tableSachRows, QString::number(tongDatCoc, 'f', 0)));

        doc.print(&printer);
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, "Lỗi xuất PDF", QString("Không thể tạo file PDF:\n%1").arg(ex.what()));
    } catch (...) {
        QMessageBox::critical(this, "Lỗi xuất PDF", "Không thể tạo file PDF.");
    }
}

void MuonTraSachWidget::xuatPhieuTraPDF(const QString& name, const QString& phone,
                                       const QString& address, const QString& bookId,
                                       const QString& bookName,
                                       const QString& borrowDate, const QString& dueDate,
                                       const QString& returnDate, int soNgayTre, double tienPhat) {

    QString fileName = QFileDialog::getSaveFileName(
        this, "Lưu Phiếu Trả PDF", "PhieuTra_" + bookId + ".pdf",
        "PDF Files (*.pdf)", nullptr, QFileDialog::DontUseNativeDialog);
    if (fileName.isEmpty()) return;
    if (!fileName.endsWith(".pdf", Qt::CaseInsensitive)) fileName += ".pdf";

    QString soPhieu = QString("PT-%1-%2").arg(bookId).arg(QDate::currentDate().toString("yyyyMMdd"));
    QString ngayLap = QDate::currentDate().toString("dd/MM/yyyy");

    double tienCocOriginal = 100000.0;
    double tienHoanTra = tienCocOriginal - tienPhat;

    QString rowPhat;
    if (tienPhat > 0) {
        rowPhat = QString(
            "<tr><td style='padding:6px 0;color:#475569;'>Tiền đặt cọc ban đầu (1 cuốn):</td>"
            "    <td style='text-align:right;font-weight:bold;color:#15803D;'>+ 100,000 VND</td></tr>"
            "<tr><td style='padding:6px 0;color:#475569;'>Trễ hạn %1 ngày (30,000 VND / ngày):</td>"
            "    <td style='text-align:right;font-weight:bold;color:#B91C1C;'>- %2 VND</td></tr>"
            "<tr><td style='padding:10px 0;font-weight:bold;font-size:14px;color:#0D9488;'>SỐ TIỀN THỰC TẾ HOÀN LẠI ĐỘC GIẢ:</td>"
            "    <td style='text-align:right;font-weight:bold;font-size:15px;color:#0D9488;border-top:2px solid #0D9488;'>%3 VND</td></tr>"
        ).arg(soNgayTre).arg(QString::number((long long)tienPhat)).arg(QString::number((long long)tienHoanTra));
    } else {
        rowPhat = QString(
            "<tr><td style='padding:6px 0;color:#475569;'>Tiền đặt cọc ban đầu (1 cuốn):</td>"
            "    <td style='text-align:right;font-weight:bold;color:#15803D;'>+ 100,000 VND</td></tr>"
            "<tr><td style='padding:6px 0;color:#475569;'>Phí phạt quá hạn:</td>"
            "    <td style='text-align:right;font-style:italic;color:#16A34A;'>0 VND (Trả đúng / trước hạn)</td></tr>"
            "<tr><td style='padding:10px 0;font-weight:bold;font-size:14px;color:#0D9488;'>SỐ TIỀN THỰC TẾ HOÀN LẠI ĐỘC GIẢ:</td>"
            "    <td style='text-align:right;font-weight:bold;font-size:15px;color:#0D9488;border-top:2px solid #0D9488;'>+ 100,000 VND</td></tr>"
        );
    }

    try {
        QPrinter printer(QPrinter::HighResolution);
        printer.setOutputFormat(QPrinter::PdfFormat);
        printer.setOutputFileName(fileName);
        printer.setPageSize(QPageSize(QPageSize::A4));
        printer.setPageMargins(QMarginsF(15, 15, 15, 15), QPageLayout::Millimeter);

        QTextDocument doc;
        doc.setPageSize(printer.pageRect(QPrinter::Point).size());
        doc.setHtml(QString(
            "<html><body style='font-family:Arial,sans-serif;font-size:13px;color:#1E293B;margin:0;padding:0;'>"
            "<div style='border:2px solid #0D9488;padding:20px;border-radius:8px;'>"
            "<div style='border:1px solid #CBD5E1;padding:20px;border-radius:6px;background-color:#FFFFFF;'>"

            // Header
            "<table style='width:100%;margin-bottom:18px;border-bottom:2px solid #0D9488;padding-bottom:10px;'>"
            "  <tr>"
            "    <td style='vertical-align:top;'>"
            "      <div style='font-size:14px;font-weight:bold;color:#0D9488;text-transform:uppercase;'>TRUNG TÂM THƯ VIỆN QUỐC GIA</div>"
            "      <div style='font-size:11px;color:#64748B;'>Hệ Thống Quản Lý Thư Viện Tự Động</div>"
            "    </td>"
            "    <td style='text-align:right;vertical-align:top;font-size:12px;color:#475569;'>"
            "      <div>Số phiếu: <b style='color:#0D9488;'>%9</b></div>"
            "      <div>Ngày lập: <b>%10</b></div>"
            "    </td>"
            "  </tr>"
            "</table>"

            // Title
            "<div style='text-align:center;margin-bottom:20px;'>"
            "  <div style='font-size:20px;font-weight:bold;color:#0D9488;text-transform:uppercase;letter-spacing:1px;'>PHIẾU XÁC NHẬN TRẢ SÁCH & HOÀN CỌC</div>"
            "</div>"

            // Section 1
            "<div style='font-size:12px;font-weight:bold;color:#0D9488;text-transform:uppercase;border-bottom:1px solid #99F6E4;padding-bottom:4px;margin-bottom:10px;'>I. THÔNG TIN ĐỘC GIẢ TRẢ SÁCH</div>"
            "<table style='width:100%;border-collapse:collapse;margin-bottom:16px;font-size:13px;'>"
            "  <tr><td style='width:22%;padding:5px 0;color:#475569;'>Họ và tên:</td>"
            "      <td style='font-weight:bold;color:#0F172A;padding:5px 8px;border-bottom:1px dashed #CBD5E1;'>%1</td>"
            "      <td style='width:22%;padding:5px 0 5px 16px;color:#475569;'>Số điện thoại:</td>"
            "      <td style='font-weight:bold;color:#0F172A;padding:5px 8px;border-bottom:1px dashed #CBD5E1;'>%2</td></tr>"
            "  <tr><td style='padding:5px 0;color:#475569;'>Địa chỉ:</td>"
            "      <td colspan='3' style='color:#0F172A;padding:5px 8px;border-bottom:1px dashed #CBD5E1;'>%3</td></tr>"
            "</table>"

            // Section 2
            "<div style='font-size:12px;font-weight:bold;color:#0D9488;text-transform:uppercase;border-bottom:1px solid #99F6E4;padding-bottom:4px;margin-bottom:10px;'>II. CHI TIẾT SÁCH TRẢ</div>"
            "<table style='width:100%;border-collapse:collapse;margin-bottom:16px;font-size:13px;'>"
            "  <tr><td style='width:22%;padding:5px 0;color:#475569;'>Mã sách:</td>"
            "      <td style='font-weight:bold;color:#0D9488;padding:5px 8px;border-bottom:1px dashed #CBD5E1;'>%4</td>"
            "      <td style='width:22%;padding:5px 0 5px 16px;color:#475569;'>Tên sách:</td>"
            "      <td style='font-weight:bold;color:#0F172A;padding:5px 8px;border-bottom:1px dashed #CBD5E1;'>%5</td></tr>"
            "  <tr><td style='padding:5px 0;color:#475569;'>Ngày mượn:</td>"
            "      <td style='color:#0F172A;padding:5px 8px;border-bottom:1px dashed #CBD5E1;'>%6</td>"
            "      <td style='padding:5px 0 5px 16px;color:#475569;'>Hạn trả:</td>"
            "      <td style='color:#0F172A;padding:5px 8px;border-bottom:1px dashed #CBD5E1;'>%7</td></tr>"
            "  <tr><td style='padding:5px 0;color:#475569;'>Ngày thực trả:</td>"
            "      <td colspan='3' style='font-weight:bold;color:#0D9488;padding:5px 8px;border-bottom:1px dashed #CBD5E1;'>%8</td></tr>"
            "</table>"

            // Section 3
            "<div style='font-size:12px;font-weight:bold;color:#0D9488;text-transform:uppercase;border-bottom:1px solid #99F6E4;padding-bottom:4px;margin-bottom:10px;'>III. TÍNH TOÁN HOÀN TIỀN CỌC & PHẠT TRỄ HẠN</div>"
            "<table style='width:100%;border-collapse:collapse;margin-bottom:16px;font-size:13px;'>%11</table>"

            // Signatures
            "<table style='width:100%;font-size:13px;margin-top:24px;'>"
            "  <tr>"
            "    <td style='width:50%;text-align:center;vertical-align:top;'>"
            "      <b>ĐỘC GIẢ NHẬN TIỀN CỌC</b><br/>"
            "      <i style='font-size:11px;color:#64748B;'>(Ký và ghi rõ họ tên)</i><br/><br/><br/><br/>"
            "      <b>%1</b>"
            "    </td>"
            "    <td style='width:50%;text-align:center;vertical-align:top;'>"
            "      <b>THỦ THƯ XÁC NHẬN TRẢ</b><br/>"
            "      <i style='font-size:11px;color:#64748B;'>(Ký và ghi rõ họ tên)</i><br/><br/><br/><br/>"
            "      <b>Quản Trị Viên</b>"
            "    </td>"
            "  </tr>"
            "</table>"

            "</div></div></body></html>"
        ).arg(name, phone, address, bookId, bookName, borrowDate, dueDate, returnDate, soPhieu, ngayLap, rowPhat));

        doc.print(&printer);
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, "Lỗi xuất PDF", QString("Không thể tạo file PDF:\n%1").arg(ex.what()));
    } catch (...) {
        QMessageBox::critical(this, "Lỗi xuất PDF", "Không thể tạo file PDF.");
    }
}
