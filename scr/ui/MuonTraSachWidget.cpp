#include "ui/MuonTraSachWidget.h"
#include "storage/DataManager.h"
#include "utils/Date.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QPrinter>
#include <QTextDocument>
#include <QFileDialog>
#include <QScrollBar>
#include <exception>

using namespace std;

// --- CSS STYLES ---
QString MuonTraSachWidget::styleNut(const QString& mauChinh) {
    return QString(
        "QPushButton {"
        "  background: %1; color: white; border: none; border-radius: 8px;"
        "  padding: 10px 24px; font-size: 13px; font-weight: bold;"
        "}"
        "QPushButton:hover { opacity: 0.9; }"
        "QPushButton:pressed { padding: 11px 23px 9px 25px; }"
    ).arg(mauChinh);
}

QString MuonTraSachWidget::styleONhap() {
    return "QLineEdit {"
           "  border: 1.5px solid #e0e0e0; border-radius: 6px;"
           "  padding: 8px 12px; font-size: 13px; background: #fafafa;"
           "  color: #263238;" // BUG FIX: ep mau chu, tranh bi trang/an theo dark mode Windows
           "}"
           "QLineEdit:focus { border: 1.5px solid #42a5f5; background: white; color: #263238; }"
           "QLineEdit:read-only { color: #455a64; }"
           "QLineEdit::selection { background: #42a5f5; color: white; }";
}

QString MuonTraSachWidget::styleDateEdit() {
    return "QDateEdit {"
           "  border: 1.5px solid #e0e0e0; border-radius: 6px;"
           "  padding: 7px 10px; font-size: 13px; background: #fafafa;"
           "  color: #263238;" // BUG FIX: ep mau chu, tranh bi trang/an theo dark mode Windows
           "}"
           "QDateEdit:focus { border: 1.5px solid #42a5f5; background: white; color: #263238; }";
}

QString MuonTraSachWidget::styleTable() {
    return "QTableWidget {"
           "  border: 1px solid #e8eaf6; border-radius: 8px; background: white;"
           "  color: #2c3e50;" // BUG FIX: ep mau chu, tranh bi trang/an theo theme toi cua he dieu hanh
           "  gridline-color: #f3f4f6; font-size: 13px;"
           "  alternate-background-color: #f8f9fc;"
           "}"
           "QTableWidget::item { color: #2c3e50; }"
           "QTableWidget::item:selected { background: #1565c0; color: white; }"
           "QHeaderView::section {"
           "  background: #1565c0; color: white; padding: 10px 8px; font-weight: bold; border: none;"
           "}";
}

QString MuonTraSachWidget::styleScroll() {
    return "QScrollArea { background: transparent; border: none; }";
}

// --- CONSTRUCTOR ---
MuonTraSachWidget::MuonTraSachWidget(LibraryManager& manager, QWidget* cha)
    : QWidget(cha), quanLy(manager) {
    thietLapGiaoDien();
    lamMoiBangSachMuon();

    // Dang ky lam Observer cua LibraryManager
    // -> moi khi co thao tac them/sua/xoa/muon/tra sach (ke ca tu man hinh khac),
    //    bang "Con lai" o tab Muon se tu dong cap nhat, khong bi lech du lieu.
    quanLy.attach(this);
}

MuonTraSachWidget::~MuonTraSachWidget() {
    // Huy dang ky khi widget bi destroy, tranh dangling pointer
    quanLy.detach(this);
}

// Goi tu dong boi LibraryManager::notifyObservers() sau moi thao tac thay doi du lieu
void MuonTraSachWidget::update() {
    lamMoiBangSachMuon(oTimSachMuon ? oTimSachMuon->text() : QString());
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

// --- TAB MƯỢN SÁCH ---
QWidget* MuonTraSachWidget::taoTabMuon() {
    QWidget* trang = new QWidget();
    QHBoxLayout* boCucNgang = new QHBoxLayout(trang);
    boCucNgang->setSpacing(16);

    // Khung trái: Danh sách sách sẵn có
    QWidget* khungBang = new QWidget();
    khungBang->setStyleSheet("background: white; border-radius: 12px;");
    QVBoxLayout* lt = new QVBoxLayout(khungBang);
    lt->setContentsMargins(16, 16, 16, 16);

    oTimSachMuon = new QLineEdit();
    oTimSachMuon->setPlaceholderText("🔍 Tìm theo Tên, Tác giả, Mã sách...");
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
    boCucNgang->addWidget(khungBang, 3);

    // Khung phải: Form Nhập
    QWidget* khungForm = new QWidget();
    khungForm->setStyleSheet("background: white; border-radius: 12px;");
    khungForm->setMinimumWidth(320);
    QWidget* noiDung = boLayoutForm(khungForm);
    QVBoxLayout* ltForm = new QVBoxLayout(noiDung);
    ltForm->setContentsMargins(16, 16, 16, 16);
    ltForm->setSpacing(8);

    auto addLbl = [&](const QString& t) {
        QLabel* l = new QLabel(t); l->setStyleSheet("font-size: 11px; font-weight: bold; color: #78909c;");
        ltForm->addWidget(l);
    };

    addLbl("MÃ SÁCH"); oMaSachMuon = new QLineEdit(); oMaSachMuon->setStyleSheet(styleONhap()); ltForm->addWidget(oMaSachMuon);
    addLbl("TÊN SÁCH"); oTenSachMuon = new QLineEdit(); oTenSachMuon->setReadOnly(true); oTenSachMuon->setStyleSheet(styleONhap()); ltForm->addWidget(oTenSachMuon);
    addLbl("HỌ TÊN ĐỘC GIẢ"); oTenNguoiMuon = new QLineEdit(); oTenNguoiMuon->setStyleSheet(styleONhap()); ltForm->addWidget(oTenNguoiMuon);
    addLbl("SỐ ĐIỆN THOẠI"); oSoDienThoaiMuon = new QLineEdit(); oSoDienThoaiMuon->setStyleSheet(styleONhap()); ltForm->addWidget(oSoDienThoaiMuon);
    addLbl("ĐỊA CHỈ"); oDiaChiMuon = new QLineEdit(); oDiaChiMuon->setStyleSheet(styleONhap()); ltForm->addWidget(oDiaChiMuon);

    addLbl("NGÀY MƯỢN"); oNgayMuon = new QDateEdit(QDate::currentDate()); oNgayMuon->setDisplayFormat("yyyy-MM-dd"); oNgayMuon->setCalendarPopup(true); oNgayMuon->setStyleSheet(styleDateEdit()); ltForm->addWidget(oNgayMuon);
    addLbl("HẠN TRẢ"); oHanTraMuon = new QDateEdit(QDate::currentDate().addDays(14)); oHanTraMuon->setDisplayFormat("yyyy-MM-dd"); oHanTraMuon->setCalendarPopup(true); oHanTraMuon->setStyleSheet(styleDateEdit()); ltForm->addWidget(oHanTraMuon);

    nutMuon = new QPushButton("✅ Xác Nhận Mượn & Xuất PDF");
    nutMuon->setStyleSheet(styleNut("#1565c0"));
    ltForm->addWidget(nutMuon);
    ltForm->addStretch();
    boCucNgang->addWidget(khungForm, 1);

    // Event connections
    connect(oTimSachMuon, &QLineEdit::textChanged, this, &MuonTraSachWidget::lamMoiBangSachMuon);
    connect(bangSachMuon, &QTableWidget::cellClicked, [this](int r, int) {
        oMaSachMuon->setText(bangSachMuon->item(r, 0)->text());
        oTenSachMuon->setText(bangSachMuon->item(r, 1)->text());
    });

    connect(nutMuon, &QPushButton::clicked, [this]() {
        QString maS = oMaSachMuon->text().trimmed();
        QString tenS = oTenSachMuon->text().trimmed();
        QString tenD = oTenNguoiMuon->text().trimmed();
        QString sdt = oSoDienThoaiMuon->text().trimmed();
        QString dc = oDiaChiMuon->text().trimmed();
        QString nm = oNgayMuon->date().toString("yyyy-MM-dd");
        QString ht = oHanTraMuon->date().toString("yyyy-MM-dd");

        if (maS.isEmpty() || tenD.isEmpty() || sdt.isEmpty()) {
            QMessageBox::warning(this, "Thông báo", "Vui lòng nhập đầy đủ thông tin độc giả và mã sách!");
            return;
        }

        // Nếu độc giả chưa tồn tại thì tạo mới qua LibraryManager (tự saveAllData + notify)
        auto& borrowers = quanLy.getBorrowers();
        bool daTonTai = false;
        for (const auto& b : borrowers) {
            if (b.getPhone() == sdt.toStdString()) { daTonTai = true; break; }
        }
        if (!daTonTai) {
            Borrower newB(tenD.toStdString(), "", sdt.toStdString(), dc.toStdString());
            quanLy.addBorrower(newB);
        }

        // Dùng LibraryManager::borrowBook -> tự động trừ số sách còn lại (available)
        // và notifyObservers() để bảng Thống Kê & Báo Cáo cập nhật realtime.
        std::string thongBaoLoi;
        bool ok = quanLy.borrowBook(maS.toStdString(), sdt.toStdString(),
                                     Date::parseDate(nm.toStdString()),
                                     Date::parseDate(ht.toStdString()), thongBaoLoi);
        if (!ok) {
            QMessageBox::warning(this, "Lỗi", QString::fromStdString(thongBaoLoi));
            return;
        }

        xuatPhieuMuonPDF(tenD, sdt, dc, maS, tenS, nm, ht);
        QMessageBox::information(this, "Thành công", "Đã lưu thông tin mượn và xuất file PDF!");

        // Xóa hết thông tin trên bảng/form Mượn để nhập lượt mượn mới cho tiện lợi
        oMaSachMuon->clear();
        oTenSachMuon->clear();
        oTenNguoiMuon->clear();
        oSoDienThoaiMuon->clear();
        oDiaChiMuon->clear();
        oNgayMuon->setDate(QDate::currentDate());
        oHanTraMuon->setDate(QDate::currentDate().addDays(14));

        // Làm mới bảng sách để cập nhật số lượng "Còn Lại" mới nhất
        lamMoiBangSachMuon(oTimSachMuon->text());
    });

    return trang;
}

// --- TAB TRẢ SÁCH ---
QWidget* MuonTraSachWidget::taoTabTra() {
    QWidget* trang = new QWidget();
    QHBoxLayout* boCucNgang = new QHBoxLayout(trang);
    boCucNgang->setSpacing(16);

    // Khung trái: Thông tin độc giả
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

    addLbl("HỌ VÀ TÊN"); txtHoTenTra = new QLineEdit(); txtHoTenTra->setStyleSheet(styleONhap()); ltTrai->addWidget(txtHoTenTra);
    addLbl("SỐ ĐIỆN THOẠI"); txtSdtTra = new QLineEdit(); txtSdtTra->setStyleSheet(styleONhap()); ltTrai->addWidget(txtSdtTra);
    addLbl("ĐỊA CHỈ"); txtDiaChiTra = new QLineEdit(); txtDiaChiTra->setStyleSheet(styleONhap()); ltTrai->addWidget(txtDiaChiTra);

    btnTimDocGia = new QPushButton("🔍 Tìm Sách Đang Mượn");
    btnTimDocGia->setStyleSheet(styleNut("#00897b"));
    ltTrai->addWidget(btnTimDocGia);
    ltTrai->addStretch();
    boCucNgang->addWidget(khungTrai, 1);

    // Khung phải: Danh sách mã sách chưa trả
    QWidget* khungPhai = new QWidget();
    khungPhai->setStyleSheet("background: white; border-radius: 12px;");
    QVBoxLayout* ltPhai = new QVBoxLayout(khungPhai);
    ltPhai->setContentsMargins(16, 16, 16, 16);

    QLabel* lblTitle = new QLabel("<b>Danh sách Mã Sách chưa trả</b>");
    lblTitle->setStyleSheet("color: #37474f; font-size: 14px;");
    ltPhai->addWidget(lblTitle);

    bangSachDangMuon = new QTableWidget();
    bangSachDangMuon->setColumnCount(3);
    bangSachDangMuon->setHorizontalHeaderLabels({"Mã Sách", "Ngày Mượn", "Hạn Trả"});
    bangSachDangMuon->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    bangSachDangMuon->setSelectionBehavior(QAbstractItemView::SelectRows);
    bangSachDangMuon->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bangSachDangMuon->setStyleSheet(styleTable());
    ltPhai->addWidget(bangSachDangMuon);

    btnXacNhanTra = new QPushButton("🔄 Xác Nhận Trả Sách & Xuất PDF");
    btnXacNhanTra->setStyleSheet(styleNut("#e67e22"));
    ltPhai->addWidget(btnXacNhanTra);

    boCucNgang->addWidget(khungPhai, 3);

    // Event connections
    connect(btnTimDocGia, &QPushButton::clicked, this, &MuonTraSachWidget::timKiemDocGiaVaLoadSachTra);

    connect(btnXacNhanTra, &QPushButton::clicked, [this]() {
        int r = bangSachDangMuon->currentRow();
        if (r < 0) {
            QMessageBox::warning(this, "Thông báo", "Vui lòng chọn Mã sách cần trả từ bảng bên phải!");
            return;
        }

        QTableWidgetItem* itMaSach = bangSachDangMuon->item(r, 0);
        QTableWidgetItem* itNgayMuon = bangSachDangMuon->item(r, 1);
        QTableWidgetItem* itHanTra = bangSachDangMuon->item(r, 2);
        if (!itMaSach || !itNgayMuon || !itHanTra) {
            QMessageBox::warning(this, "Thông báo", "Dữ liệu dòng đã chọn không hợp lệ. Vui lòng tìm lại độc giả!");
            return;
        }

        QString maSach = itMaSach->text();
        QString ngayMuon = itNgayMuon->text();
        QString hanTra = itHanTra->text();
        QString ngayThucTra = QDate::currentDate().toString("yyyy-MM-dd");

        QString tenD = txtHoTenTra->text().trimmed();
        QString sdt = txtSdtTra->text().trimmed();
        QString dc = txtDiaChiTra->text().trimmed();

        // Dùng LibraryManager::returnBook -> tự động cộng lại số sách còn lại (available)
        // và notifyObservers() để bảng Thống Kê & Báo Cáo cập nhật realtime.
        double tienPhat = 0.0;
        std::string thongBaoLoi;
        bool ok = quanLy.returnBook(maSach.toStdString(), sdt.toStdString(),
                                     Date::parseDate(ngayThucTra.toStdString()),
                                     tienPhat, thongBaoLoi);
        if (!ok) {
            QMessageBox::warning(this, "Lỗi", QString::fromStdString(thongBaoLoi));
            return;
        }

        // Tính số ngày trễ (chỉ tính khi trả sau hạn) để hiển thị cùng tiền phạt trên PDF
        // Luu y: "hanTra" lay tu bang co dinh dang "d/M/yyyy" (do Date::toString() sinh ra),
        // con "ngayThucTra" dang dinh dang "yyyy-MM-dd" -> phai parse dung tung dinh dang.
        QDate ngayHanTraQ = QDate::fromString(hanTra, "d/M/yyyy");
        QDate ngayThucTraQ = QDate::fromString(ngayThucTra, "yyyy-MM-dd");
        int soNgayTre = ngayHanTraQ.daysTo(ngayThucTraQ);
        if (soNgayTre < 0) soNgayTre = 0;

        // Tải PDF có dòng *** ĐÃ TRẢ SÁCH *** kèm tiền phạt (nếu có)
        xuatPhieuTraPDF(tenD, sdt, dc, maSach, ngayMuon, hanTra, ngayThucTra, soNgayTre, tienPhat);

        QString thongBaoThanhCong = "Đã xác nhận trả sách và tự động xóa dữ liệu mượn!";
        if (tienPhat > 0) {
            thongBaoThanhCong += QString("\nTrễ %1 ngày - Tiền phạt: %2 VND")
                                      .arg(soNgayTre).arg(tienPhat, 0, 'f', 0);
        }
        QMessageBox::information(this, "Thành công", thongBaoThanhCong);

        // Xóa hết thông tin trên bảng/form Trả để tìm độc giả khác cho tiện lợi
        txtHoTenTra->clear();
        txtSdtTra->clear();
        txtDiaChiTra->clear();
        bangSachDangMuon->setRowCount(0);
    });

    return trang;
}

// --- LOGIC PHỤ ---
void MuonTraSachWidget::chuyenTabMuon() { vungNoi->setCurrentIndex(0); nhanTieuTrang->setText("📥  Mượn Sách"); }
void MuonTraSachWidget::chuyenTabTra() { vungNoi->setCurrentIndex(1); nhanTieuTrang->setText("📤  Trả Sách"); }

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
    QString sdt = txtSdtTra->text().trimmed();
    QString ten = txtHoTenTra->text().trimmed();
    bangSachDangMuon->setRowCount(0);

    auto& borrowers = DataManager::getInstance()->getBorrowers();
    bool timThay = false;

    for (const auto& b : borrowers) {
        if ((!sdt.isEmpty() && b.getPhone() == sdt.toStdString()) || 
            (!ten.isEmpty() && b.getName() == ten.toStdString())) {
            
            timThay = true;
            if (txtHoTenTra->text().isEmpty()) txtHoTenTra->setText(QString::fromStdString(b.getName()));
            if (txtSdtTra->text().isEmpty()) txtSdtTra->setText(QString::fromStdString(b.getPhone()));
            if (txtDiaChiTra->text().isEmpty()) txtDiaChiTra->setText(QString::fromStdString(b.getAddress()));

            for (const auto& info : b.getBorrowingHistory()) {
                if (!info.isReturned()) {
                    int r = bangSachDangMuon->rowCount();
                    bangSachDangMuon->insertRow(r);
                    bangSachDangMuon->setItem(r, 0, new QTableWidgetItem(QString::fromStdString(info.bookId)));
                    bangSachDangMuon->setItem(r, 1, new QTableWidgetItem(QString::fromStdString(info.borrowDate.toString())));
                    bangSachDangMuon->setItem(r, 2, new QTableWidgetItem(QString::fromStdString(info.dueDate.toString())));
                }
            }
            break;
        }
    }

    if (!timThay) {
        QMessageBox::warning(this, "Thông báo", "Không tìm thấy thông tin lượt mượn của độc giả này!");
    }
}

// --- HÀM XUẤT FILE PDF ---
void MuonTraSachWidget::xuatPhieuMuonPDF(const QString& name, const QString& phone, 
                                        const QString& address, const QString& bookId, 
                                        const QString& bookName, const QString& borrowDate, 
                                        const QString& dueDate) {
    // Dùng dialog không phải native để tránh lỗi crash COM/threading đã biết
    // của Qt6 (build MinGW) trên Windows khi mở hộp thoại lưu file gốc hệ điều hành.
    QString fileName = QFileDialog::getSaveFileName(
        this, "Lưu Phiếu Mượn PDF", "PhieuMuon_" + bookId + ".pdf",
        "PDF Files (*.pdf)", nullptr, QFileDialog::DontUseNativeDialog);
    if (fileName.isEmpty()) return;
    if (!fileName.endsWith(".pdf", Qt::CaseInsensitive)) fileName += ".pdf";

    try {
        QPrinter printer(QPrinter::HighResolution);
        printer.setOutputFormat(QPrinter::PdfFormat);
        printer.setOutputFileName(fileName);

        QTextDocument doc;
        doc.setHtml(QString(
            "<div style='font-family: Arial; padding: 20px; border: 2px solid #1565c0;'>"
            "<h2 style='text-align: center; color: #1565c0;'>PHIẾU MƯỢN SÁCH</h2><hr>"
            "<p><b>Độc giả:</b> %1</p><p><b>SĐT:</b> %2</p><p><b>Địa chỉ:</b> %3</p><hr>"
            "<p><b>Mã Sách:</b> %4</p><p><b>Tên Sách:</b> %5</p>"
            "<p><b>Ngày Mượn:</b> %6</p><p><b>Hạn Trả:</b> %7</p>"
            "</div>"
        ).arg(name, phone, address, bookId, bookName, borrowDate, dueDate));
        doc.print(&printer);
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, "Lỗi xuất PDF",
            QString("Không thể tạo file PDF:\n%1").arg(ex.what()));
    } catch (...) {
        QMessageBox::critical(this, "Lỗi xuất PDF",
            "Không thể tạo file PDF do lỗi không xác định. Vui lòng kiểm tra đường dẫn lưu file.");
    }
}

void MuonTraSachWidget::xuatPhieuTraPDF(const QString& name, const QString& phone, 
                                       const QString& address, const QString& bookId, 
                                       const QString& borrowDate, const QString& dueDate, 
                                       const QString& returnDate, int soNgayTre, double tienPhat) {
    // Dùng dialog không phải native để tránh lỗi crash COM/threading đã biết
    // của Qt6 (build MinGW) trên Windows khi mở hộp thoại lưu file gốc hệ điều hành.
    QString fileName = QFileDialog::getSaveFileName(
        this, "Lưu Hóa Đơn Trả PDF", "PhieuTra_" + bookId + ".pdf",
        "PDF Files (*.pdf)", nullptr, QFileDialog::DontUseNativeDialog);
    if (fileName.isEmpty()) return;
    if (!fileName.endsWith(".pdf", Qt::CaseInsensitive)) fileName += ".pdf";

    // Dòng thông tin tiền phạt: đỏ nếu có phạt, xanh nếu trả đúng/trước hạn
    QString dongTienPhat;
    if (tienPhat > 0) {
        dongTienPhat = QString(
            "<p><b>Số ngày trễ:</b> %1 ngày</p>"
            "<p style='color:#c62828;'><b>Tiền phạt:</b> %2 VND (%1 ngày x 30,000 VND/ngày)</p>"
        ).arg(soNgayTre).arg(tienPhat, 0, 'f', 0);
    } else {
        dongTienPhat = "<p style='color:#2e7d32;'><b>Tiền phạt:</b> Không có (trả đúng/trước hạn)</p>";
    }

    try {
        QPrinter printer(QPrinter::HighResolution);
        printer.setOutputFormat(QPrinter::PdfFormat);
        printer.setOutputFileName(fileName);

        QTextDocument doc;
        doc.setHtml(QString(
            "<div style='font-family: Arial; padding: 20px; border: 2px solid #2e7d32;'>"
            "<h2 style='text-align: center; color: #2e7d32;'>PHIẾU XÁC NHẬN TRẢ SÁCH</h2><hr>"
            "<p><b>Độc giả:</b> %1</p><p><b>SĐT:</b> %2</p><p><b>Địa chỉ:</b> %3</p><hr>"
            "<p><b>Mã Sách:</b> %4</p><p><b>Ngày Mượn:</b> %5</p><p><b>Hạn Trả:</b> %6</p>"
            "<p><b>Ngày Thực Trả:</b> %7</p><hr>%8<br>"
            "<h2 style='text-align: center; color: #c62828;'>*** ĐÃ TRẢ SÁCH ***</h2>"
            "</div>"
        ).arg(name, phone, address, bookId, borrowDate, dueDate, returnDate, dongTienPhat));
        doc.print(&printer);
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, "Lỗi xuất PDF",
            QString("Không thể tạo file PDF:\n%1").arg(ex.what()));
    } catch (...) {
        QMessageBox::critical(this, "Lỗi xuất PDF",
            "Không thể tạo file PDF do lỗi không xác định. Vui lòng kiểm tra đường dẫn lưu file.");
    }
}