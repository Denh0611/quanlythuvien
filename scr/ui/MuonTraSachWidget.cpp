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
           "}"
           "QLineEdit:focus { border: 1.5px solid #42a5f5; background: white; }";
}

QString MuonTraSachWidget::styleDateEdit() {
    return "QDateEdit {"
           "  border: 1.5px solid #e0e0e0; border-radius: 6px;"
           "  padding: 7px 10px; font-size: 13px; background: #fafafa;"
           "}"
           "QDateEdit:focus { border: 1.5px solid #42a5f5; background: white; }";
}

QString MuonTraSachWidget::styleTable() {
    return "QTableWidget {"
           "  border: 1px solid #e8eaf6; border-radius: 8px; background: white;"
           "  gridline-color: #f3f4f6; font-size: 13px;"
           "}"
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

        auto& borrowers = DataManager::getInstance()->getBorrowers();
        Borrower* target = nullptr;
        for (auto& b : borrowers) {
            if (b.getPhone() == sdt.toStdString()) { target = &b; break; }
        }

        if (!target) {
            Borrower newB(tenD.toStdString(), "", sdt.toStdString(), dc.toStdString());
            newB.addBorrow(maS.toStdString(), Date::parseDate(nm.toStdString()), Date::parseDate(ht.toStdString()));
            borrowers.push_back(newB);
        } else {
            target->addBorrow(maS.toStdString(), Date::parseDate(nm.toStdString()), Date::parseDate(ht.toStdString()));
        }

        DataManager::getInstance()->saveAllData();
        xuatPhieuMuonPDF(tenD, sdt, dc, maS, tenS, nm, ht);
        QMessageBox::information(this, "Thành công", "Đã lưu thông tin mượn và xuất file PDF!");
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

        QString maSach = bangSachDangMuon->item(r, 0)->text();
        QString ngayMuon = bangSachDangMuon->item(r, 1)->text();
        QString hanTra = bangSachDangMuon->item(r, 2)->text();
        QString ngayThucTra = QDate::currentDate().toString("yyyy-MM-dd");

        QString tenD = txtHoTenTra->text().trimmed();
        QString sdt = txtSdtTra->text().trimmed();
        QString dc = txtDiaChiTra->text().trimmed();

        // 1. Cập nhật trả / xóa khỏi json
        auto& borrowers = DataManager::getInstance()->getBorrowers();
        for (auto& b : borrowers) {
            if (b.getPhone() == sdt.toStdString()) {
                b.returnBorrow(maSach.toStdString(), ngayThucTra.toStdString());
                break;
            }
        }
        DataManager::getInstance()->saveAllData();

        // 2. Tải PDF có dòng *** ĐÃ TRẢ SÁCH ***
        xuatPhieuTraPDF(tenD, sdt, dc, maSach, ngayMuon, hanTra, ngayThucTra);

        QMessageBox::information(this, "Thành công", "Đã xác nhận trả sách và tự động xóa dữ liệu mượn!");
        bangSachDangMuon->removeRow(r);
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
    QString fileName = QFileDialog::getSaveFileName(this, "Lưu Phiếu Mượn PDF", "PhieuMuon_" + bookId + ".pdf", "PDF Files (*.pdf)");
    if (fileName.isEmpty()) return;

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
}

void MuonTraSachWidget::xuatPhieuTraPDF(const QString& name, const QString& phone, 
                                       const QString& address, const QString& bookId, 
                                       const QString& borrowDate, const QString& dueDate, 
                                       const QString& returnDate) {
    QString fileName = QFileDialog::getSaveFileName(this, "Lưu Hóa Đơn Trả PDF", "PhieuTra_" + bookId + ".pdf", "PDF Files (*.pdf)");
    if (fileName.isEmpty()) return;

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);

    QTextDocument doc;
    doc.setHtml(QString(
        "<div style='font-family: Arial; padding: 20px; border: 2px solid #2e7d32;'>"
        "<h2 style='text-align: center; color: #2e7d32;'>PHIẾU XÁC NHẬN TRẢ SÁCH</h2><hr>"
        "<p><b>Độc giả:</b> %1</p><p><b>SĐT:</b> %2</p><p><b>Địa chỉ:</b> %3</p><hr>"
        "<p><b>Mã Sách:</b> %4</p><p><b>Ngày Mượn:</b> %5</p><p><b>Hạn Trả:</b> %6</p>"
        "<p><b>Ngày Thực Trả:</b> %7</p><br>"
        "<h2 style='text-align: center; color: #c62828;'>*** ĐÃ TRẢ SÁCH ***</h2>"
        "</div>"
    ).arg(name, phone, address, bookId, borrowDate, dueDate, returnDate));
    doc.print(&printer);
}