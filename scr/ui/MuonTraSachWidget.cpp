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

        auto& borrowers = quanLy.getBorrowers();
        bool daTonTai = false;
        for (const auto& b : borrowers) {
            if (b.getPhone() == sdt.toStdString()) { daTonTai = true; break; }
        }
        if (!daTonTai) {
            Borrower newB(tenD.toStdString(), "", sdt.toStdString(), dc.toStdString());
            quanLy.addBorrower(newB);
        }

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

        oMaSachMuon->clear();
        oTenSachMuon->clear();
        oTenNguoiMuon->clear();
        oSoDienThoaiMuon->clear();
        oDiaChiMuon->clear();
        oNgayMuon->setDate(QDate::currentDate());
        oHanTraMuon->setDate(QDate::currentDate().addDays(14));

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

    addLbl("HỌ VÀ TÊN"); txtHoTenTra = new QLineEdit(); txtHoTenTra->setStyleSheet(styleONhap()); ltTrai->addWidget(txtHoTenTra);
    addLbl("SỐ ĐIỆN THOẠI"); txtSdtTra = new QLineEdit(); txtSdtTra->setStyleSheet(styleONhap()); ltTrai->addWidget(txtSdtTra);
    addLbl("ĐỊA CHỈ"); txtDiaChiTra = new QLineEdit(); txtDiaChiTra->setStyleSheet(styleONhap()); ltTrai->addWidget(txtDiaChiTra);

    btnTimDocGia = new QPushButton("🔍 Tìm Sách Đang Mượn");
    btnTimDocGia->setStyleSheet(styleNut("#00897b"));
    ltTrai->addWidget(btnTimDocGia);
    ltTrai->addStretch();
    boCucNgang->addWidget(khungTrai, 1);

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

        // Tìm tên sách từ quanLy
        QString tenSach = "Sách thư viện";
        auto allBooks = quanLy.getBooks();
        for (const auto& bk : allBooks) {
            if (bk.getId() == maSach.toStdString()) {
                tenSach = QString::fromStdString(bk.getTitle());
                break;
            }
        }

        QString tenD = txtHoTenTra->text().trimmed();
        QString sdt = txtSdtTra->text().trimmed();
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
        QDate ngayThucTraQ = QDate::fromString(ngayThucTra, "yyyy-MM-dd");
        int soNgayTre = ngayHanTraQ.daysTo(ngayThucTraQ);
        if (soNgayTre < 0) soNgayTre = 0;

        xuatPhieuTraPDF(tenD, sdt, dc, maSach, tenSach, ngayMuon, hanTra, ngayThucTra, soNgayTre, tienPhat);

        QString thongBaoThanhCong = "Đã xác nhận trả sách và tự động xóa dữ liệu mượn!";
        if (tienPhat > 0) {
            thongBaoThanhCong += QString("\nTrễ %1 ngày - Tiền phạt: %2 VND")
                                      .arg(soNgayTre).arg(tienPhat, 0, 'f', 0);
        }
        QMessageBox::information(this, "Thành công", thongBaoThanhCong);

        txtHoTenTra->clear();
        txtSdtTra->clear();
        txtDiaChiTra->clear();
        bangSachDangMuon->setRowCount(0);
    });

    return trang;
}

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

void MuonTraSachWidget::xuatPhieuMuonPDF(const QString& name, const QString& phone,
                                        const QString& address, const QString& bookId,
                                        const QString& bookName, const QString& borrowDate,
                                        const QString& dueDate) {

    QString fileName = QFileDialog::getSaveFileName(
        this, "Lưu Phiếu Mượn PDF", "PhieuMuon_" + bookId + ".pdf",
        "PDF Files (*.pdf)", nullptr, QFileDialog::DontUseNativeDialog);
    if (fileName.isEmpty()) return;
    if (!fileName.endsWith(".pdf", Qt::CaseInsensitive)) fileName += ".pdf";

    QString soPhieu = QString("PM-%1-%2").arg(bookId).arg(QDate::currentDate().toString("yyyyMMdd"));
    QString ngayLap = QDate::currentDate().toString("dd/MM/yyyy");

    try {
        QPrinter printer(QPrinter::HighResolution);
        printer.setOutputFormat(QPrinter::PdfFormat);
        printer.setOutputFileName(fileName);
        printer.setPageSize(QPageSize(QPageSize::A4));
        printer.setPageMargins(QMarginsF(20, 20, 20, 20), QPageLayout::Millimeter);

        QTextDocument doc;
        doc.setPageSize(printer.pageRect(QPrinter::Point).size());
        doc.setHtml(QString(
            "<html><body style='font-family:\"Times New Roman\",Times,serif;font-size:13px;color:#111;margin:0;padding:0;'>"
            "<div style='border:2px solid #111;padding:24px 30px;'>"
            "<div style='border:1px solid #333;padding:20px 24px;'>"
            
            // Header
            "<div style='text-align:center;border-bottom:2px solid #111;padding-bottom:12px;margin-bottom:20px;'>"
            "  <div style='font-size:14px;font-weight:bold;letter-spacing:1px;text-transform:uppercase;'>THƯ VIỆN</div>"
            "  <div style='font-size:22px;font-weight:bold;text-transform:uppercase;margin:8px 0 6px;letter-spacing:2px;'>PHIẾU MƯỢN SÁCH</div>"
            "  <table style='width:100%;font-size:12.5px;font-style:italic;color:#333;margin-top:6px;'>"
            "    <tr><td style='text-align:left;'>Số phiếu: <b>%8</b></td>"
            "        <td style='text-align:right;'>Ngày lập: <b>%9</b></td></tr>"
            "  </table>"
            "</div>"
            
            // Part I
            "<div style='font-size:12.5px;font-weight:bold;text-transform:uppercase;"
            "border-bottom:1px solid #555;padding-bottom:4px;margin-bottom:12px;'>I. THÔNG TIN ĐỘC GIẢ</div>"
            "<table style='width:100%;border-collapse:collapse;margin-bottom:20px;font-size:13px;'>"
            "  <tr><td style='width:35%;padding:6px 0;'>Họ và tên:</td>"
            "      <td style='font-weight:bold;border-bottom:1px dotted #888;padding:6px 8px;'>%1</td></tr>"
            "  <tr><td style='padding:6px 0;'>Số điện thoại:</td>"
            "      <td style='border-bottom:1px dotted #888;padding:6px 8px;'>%2</td></tr>"
            "  <tr><td style='padding:6px 0;'>Địa chỉ:</td>"
            "      <td style='border-bottom:1px dotted #888;padding:6px 8px;'>%3</td></tr>"
            "</table>"

            // Part II
            "<div style='font-size:12.5px;font-weight:bold;text-transform:uppercase;"
            "border-bottom:1px solid #555;padding-bottom:4px;margin-bottom:12px;'>II. THÔNG TIN SÁCH MƯỢN</div>"
            "<table style='width:100%;border-collapse:collapse;margin-bottom:20px;font-size:13px;'>"
            "  <tr><td style='width:35%;padding:6px 0;'>Mã sách:</td>"
            "      <td style='font-weight:bold;border-bottom:1px dotted #888;padding:6px 8px;'>%4</td></tr>"
            "  <tr><td style='padding:6px 0;'>Tên sách:</td>"
            "      <td style='font-weight:bold;border-bottom:1px dotted #888;padding:6px 8px;'>%5</td></tr>"
            "  <tr><td style='padding:6px 0;'>Số lượng:</td>"
            "      <td style='font-weight:bold;border-bottom:1px dotted #888;padding:6px 8px;'>1 cuốn</td></tr>"
            "  <tr><td style='padding:6px 0;'>Ngày mượn:</td>"
            "      <td style='border-bottom:1px dotted #888;padding:6px 8px;'>%6</td></tr>"
            "  <tr><td style='padding:6px 0;'>Hạn trả:</td>"
            "      <td style='font-weight:bold;border-bottom:1px dotted #888;padding:6px 8px;'>%7</td></tr>"
            "</table>"

            // Note Box
            "<div style='border:1px solid #555;background-color:#fafafa;padding:12px 16px;margin-top:10px;"
            "font-size:12.5px;font-style:italic;color:#222;'>"
            "  <b>Cam kết:</b> Độc giả cam kết giữ gìn sách cẩn thận, không làm hư hỏng và trả sách đúng hạn."
            "  Phí phạt trễ hạn: <b>30,000 VND / ngày</b>."
            "</div>"

            "</div></div></body></html>"
        ).arg(name, phone, address, bookId, bookName, borrowDate, dueDate, soPhieu, ngayLap));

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

    QString rowPhat;
    if (tienPhat > 0) {
        rowPhat = QString(
            "<tr><td style='width:35%;padding:6px 0;'>Số ngày trễ hạn:</td>"
            "    <td style='border-bottom:1px dotted #888;padding:6px 8px;font-weight:bold;'>%1 ngày</td></tr>"
            "<tr><td style='padding:6px 0;'>Mức phạt:</td>"
            "    <td style='border-bottom:1px dotted #888;padding:6px 8px;'>30,000 VND / ngày</td></tr>"
            "<tr><td style='padding:6px 0;font-weight:bold;'>Tổng tiền phạt:</td>"
            "    <td style='border-bottom:1px solid #111;padding:6px 8px;font-weight:bold;font-size:14px;'>%2 VND</td></tr>"
        ).arg(soNgayTre).arg(QString::number((long long)tienPhat));
    } else {
        rowPhat = "<tr><td style='width:35%;padding:6px 0;'>Tiền phạt:</td>"
                  "    <td style='border-bottom:1px dotted #888;padding:6px 8px;font-style:italic;'>Không có (Trả đúng / trước hạn)</td></tr>";
    }

    try {
        QPrinter printer(QPrinter::HighResolution);
        printer.setOutputFormat(QPrinter::PdfFormat);
        printer.setOutputFileName(fileName);
        printer.setPageSize(QPageSize(QPageSize::A4));
        printer.setPageMargins(QMarginsF(20, 20, 20, 20), QPageLayout::Millimeter);

        QTextDocument doc;
        doc.setPageSize(printer.pageRect(QPrinter::Point).size());
        doc.setHtml(QString(
            "<html><body style='font-family:\"Times New Roman\",Times,serif;font-size:13px;color:#111;margin:0;padding:0;'>"
            "<div style='border:2px solid #111;padding:24px 30px;'>"
            "<div style='border:1px solid #333;padding:20px 24px;'>"

            // Header
            "<div style='text-align:center;border-bottom:2px solid #111;padding-bottom:12px;margin-bottom:20px;'>"
            "  <div style='font-size:14px;font-weight:bold;letter-spacing:1px;text-transform:uppercase;'>THƯ VIỆN</div>"
            "  <div style='font-size:22px;font-weight:bold;text-transform:uppercase;margin:8px 0 6px;letter-spacing:2px;'>PHIẾU XÁC NHẬN TRẢ SÁCH</div>"
            "  <table style='width:100%;font-size:12.5px;font-style:italic;color:#333;margin-top:6px;'>"
            "    <tr><td style='text-align:left;'>Số phiếu: <b>%9</b></td>"
            "        <td style='text-align:right;'>Ngày lập: <b>%10</b></td></tr>"
            "  </table>"
            "</div>"

            // Part I
            "<div style='font-size:12.5px;font-weight:bold;text-transform:uppercase;"
            "border-bottom:1px solid #555;padding-bottom:4px;margin-bottom:12px;'>I. THÔNG TIN ĐỘC GIẢ</div>"
            "<table style='width:100%;border-collapse:collapse;margin-bottom:20px;font-size:13px;'>"
            "  <tr><td style='width:35%;padding:6px 0;'>Họ và tên:</td>"
            "      <td style='font-weight:bold;border-bottom:1px dotted #888;padding:6px 8px;'>%1</td></tr>"
            "  <tr><td style='padding:6px 0;'>Số điện thoại:</td>"
            "      <td style='border-bottom:1px dotted #888;padding:6px 8px;'>%2</td></tr>"
            "  <tr><td style='padding:6px 0;'>Địa chỉ:</td>"
            "      <td style='border-bottom:1px dotted #888;padding:6px 8px;'>%3</td></tr>"
            "</table>"

            // Part II
            "<div style='font-size:12.5px;font-weight:bold;text-transform:uppercase;"
            "border-bottom:1px solid #555;padding-bottom:4px;margin-bottom:12px;'>II. THÔNG TIN SÁCH TRẢ</div>"
            "<table style='width:100%;border-collapse:collapse;margin-bottom:20px;font-size:13px;'>"
            "  <tr><td style='width:35%;padding:6px 0;'>Mã sách:</td>"
            "      <td style='font-weight:bold;border-bottom:1px dotted #888;padding:6px 8px;'>%4</td></tr>"
            "  <tr><td style='padding:6px 0;'>Tên sách:</td>"
            "      <td style='font-weight:bold;border-bottom:1px dotted #888;padding:6px 8px;'>%5</td></tr>"
            "  <tr><td style='padding:6px 0;'>Số lượng:</td>"
            "      <td style='font-weight:bold;border-bottom:1px dotted #888;padding:6px 8px;'>1 cuốn</td></tr>"
            "  <tr><td style='padding:6px 0;'>Ngày mượn:</td>"
            "      <td style='border-bottom:1px dotted #888;padding:6px 8px;'>%6</td></tr>"
            "  <tr><td style='padding:6px 0;'>Hạn trả:</td>"
            "      <td style='border-bottom:1px dotted #888;padding:6px 8px;'>%7</td></tr>"
            "  <tr><td style='padding:6px 0;'>Ngày thực trả:</td>"
            "      <td style='font-weight:bold;border-bottom:1px dotted #888;padding:6px 8px;'>%8</td></tr>"
            "</table>"

            // Part III
            "<div style='font-size:12.5px;font-weight:bold;text-transform:uppercase;"
            "border-bottom:1px solid #555;padding-bottom:4px;margin-bottom:12px;'>III. TÌNH TRẠNG TRẢ SÁCH</div>"
            "<table style='width:100%;border-collapse:collapse;margin-bottom:20px;font-size:13px;'>%11</table>"

            // Khung xác nhận
            "<div style='border:1px solid #555;background-color:#fafafa;padding:10px 16px;margin-top:10px;"
            "text-align:center;font-size:13px;font-weight:bold;letter-spacing:1px;'>"
            "  Đã nhận lại sách &mdash; Xác nhận hoàn tất"
            "</div>"

            "</div></div></body></html>"
        ).arg(name, phone, address, bookId, bookName, borrowDate, dueDate, returnDate, soPhieu, ngayLap, rowPhat));

        doc.print(&printer);
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, "Lỗi xuất PDF", QString("Không thể tạo file PDF:\n%1").arg(ex.what()));
    } catch (...) {
        QMessageBox::critical(this, "Lỗi xuất PDF", "Không thể tạo file PDF.");
    }
}
