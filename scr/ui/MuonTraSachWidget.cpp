// MuonTraSachWidget.cpp
// Phan nay do TV4 phu trach (Muon/Tra sach).
// File stub nay duoc tao de build khong bi loi trong khi TV4 chua hoan thanh.
// TV4 can dien day du implementation vao day.

#include "ui/MuonTraSachWidget.h"
#include <QDateTime>
#include <QMessageBox>

// ─────────────────────────────────────────────────────────────
// Constructor
// ─────────────────────────────────────────────────────────────
MuonTraSachWidget::MuonTraSachWidget(LibraryManager& manager, QWidget* cha)
    : QWidget(cha), quanLy(manager),
      nutTabMuon(nullptr), nutTabTra(nullptr), vungNoi(nullptr),
      oTimSachMuon(nullptr), bangSachMuon(nullptr),
      oMaSachMuon(nullptr), oTenSachMuon(nullptr),
      oMaNguoiMuon(nullptr), oTenNguoiMuon(nullptr),
      nutMuon(nullptr), nhanThongBaoMuon(nullptr),
      oTimSachTra(nullptr), bangSachTra(nullptr),
      oMaPhieuTra(nullptr), oTenSachTra(nullptr),
      oMaNguoiTra(nullptr), oTenNguoiTra(nullptr),
      oHanTra(nullptr), nhanTienPhat(nullptr),
      nutTra(nullptr), nhanThongBaoTra(nullptr)
{
    thietLapGiaoDien();
}

// ─────────────────────────────────────────────────────────────
// Thiet lap giao dien chinh (stub - TV4 can hoan thien)
// ─────────────────────────────────────────────────────────────
void MuonTraSachWidget::thietLapGiaoDien() {
    QVBoxLayout* boCuc = new QVBoxLayout(this);
    boCuc->setContentsMargins(0, 0, 0, 0);
    boCuc->setSpacing(0);

    // --- Thanh tieu de ---
    QWidget* thanhTieuDe = new QWidget(this);
    thanhTieuDe->setFixedHeight(70);
    thanhTieuDe->setStyleSheet(
        "background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "  stop:0 #E65100, stop:1 #BF360C);"
    );
    QHBoxLayout* boCucTieuDe = new QHBoxLayout(thanhTieuDe);
    boCucTieuDe->setContentsMargins(24, 0, 24, 0);

    QLabel* nhanIcon = new QLabel("🔄", thanhTieuDe);
    nhanIcon->setStyleSheet("font-size: 28px; background: transparent;");
    QLabel* nhanTieuDe = new QLabel("Mượn / Trả Sách", thanhTieuDe);
    nhanTieuDe->setStyleSheet(
        "color: white; font-size: 20px; font-weight: bold; background: transparent;"
    );
    boCucTieuDe->addWidget(nhanIcon);
    boCucTieuDe->addWidget(nhanTieuDe);
    boCucTieuDe->addStretch();

    // --- Thanh tab ---
    QWidget* thanhTab = new QWidget(this);
    thanhTab->setFixedHeight(50);
    thanhTab->setStyleSheet("background-color: #FFFFFF; border-bottom: 2px solid #E5E7EB;");
    QHBoxLayout* boCucTab = new QHBoxLayout(thanhTab);
    boCucTab->setContentsMargins(16, 0, 16, 0);
    boCucTab->setSpacing(4);

    nutTabMuon = new QPushButton("📤  Mượn Sách", thanhTab);
    nutTabTra  = new QPushButton("📥  Trả Sách",  thanhTab);
    for (QPushButton* n : {nutTabMuon, nutTabTra}) {
        n->setCursor(Qt::PointingHandCursor);
        n->setFixedHeight(36);
        n->setStyleSheet(styleTab(false));
        boCucTab->addWidget(n);
    }
    boCucTab->addStretch();
    nutTabMuon->setStyleSheet(styleTab(true));

    // --- StackedWidget ---
    vungNoi = new QStackedWidget(this);
    vungNoi->addWidget(taoTabMuon());
    vungNoi->addWidget(taoTabTra());

    boCuc->addWidget(thanhTieuDe);
    boCuc->addWidget(thanhTab);
    boCuc->addWidget(vungNoi, 1);

    connect(nutTabMuon, &QPushButton::clicked, this, &MuonTraSachWidget::chuyenTabMuon);
    connect(nutTabTra,  &QPushButton::clicked, this, &MuonTraSachWidget::chuyenTabTra);
}

// ─────────────────────────────────────────────────────────────
// Tab Muon sach (stub)
// ─────────────────────────────────────────────────────────────
QWidget* MuonTraSachWidget::taoTabMuon() {
    QWidget* vung = new QWidget();
    QVBoxLayout* boCuc = new QVBoxLayout(vung);
    boCuc->setContentsMargins(24, 20, 24, 20);
    boCuc->setSpacing(12);

    QLabel* nhanTieuDe = new QLabel("📤  Mượn sách");
    nhanTieuDe->setStyleSheet("font-size: 16px; font-weight: bold; color: #E65100;");

    // Bang sach co san de muon
    oTimSachMuon = new QLineEdit();
    oTimSachMuon->setPlaceholderText("🔍 Tìm sách theo tên, mã...");
    oTimSachMuon->setStyleSheet(styleONhap());

    bangSachMuon = new QTableWidget();
    bangSachMuon->setColumnCount(4);
    bangSachMuon->setHorizontalHeaderLabels({"Mã sách", "Tên sách", "Tác giả", "Còn lại"});
    bangSachMuon->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    bangSachMuon->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bangSachMuon->setSelectionBehavior(QAbstractItemView::SelectRows);
    bangSachMuon->verticalHeader()->setVisible(false);
    bangSachMuon->setStyleSheet(styleTable());

    // Form thong tin
    QGridLayout* luoi = new QGridLayout();
    oMaSachMuon  = new QLineEdit(); oMaSachMuon->setPlaceholderText("Mã sách");     oMaSachMuon->setReadOnly(true);  oMaSachMuon->setStyleSheet(styleONhap());
    oTenSachMuon = new QLineEdit(); oTenSachMuon->setPlaceholderText("Tên sách");   oTenSachMuon->setReadOnly(true); oTenSachMuon->setStyleSheet(styleONhap());
    oMaNguoiMuon = new QLineEdit(); oMaNguoiMuon->setPlaceholderText("Mã người mượn"); oMaNguoiMuon->setStyleSheet(styleONhap());
    oTenNguoiMuon= new QLineEdit(); oTenNguoiMuon->setPlaceholderText("Tên người mượn"); oTenNguoiMuon->setReadOnly(true); oTenNguoiMuon->setStyleSheet(styleONhap());

    luoi->addWidget(new QLabel("Mã sách:"),       0, 0); luoi->addWidget(oMaSachMuon,   0, 1);
    luoi->addWidget(new QLabel("Tên sách:"),      0, 2); luoi->addWidget(oTenSachMuon,  0, 3);
    luoi->addWidget(new QLabel("Mã người mượn:"),1, 0); luoi->addWidget(oMaNguoiMuon,  1, 1);
    luoi->addWidget(new QLabel("Tên người mượn:"),1,2); luoi->addWidget(oTenNguoiMuon, 1, 3);

    nutMuon = new QPushButton("📤  Xác nhận mượn sách");
    nutMuon->setCursor(Qt::PointingHandCursor);
    nutMuon->setFixedHeight(42);
    nutMuon->setStyleSheet(styleNut("#E65100"));

    nhanThongBaoMuon = new QLabel("");
    nhanThongBaoMuon->setAlignment(Qt::AlignCenter);
    nhanThongBaoMuon->setStyleSheet("font-size: 13px;");

    boCuc->addWidget(nhanTieuDe);
    boCuc->addWidget(oTimSachMuon);
    boCuc->addWidget(bangSachMuon, 1);
    boCuc->addLayout(luoi);
    boCuc->addWidget(nutMuon);
    boCuc->addWidget(nhanThongBaoMuon);

    connect(oTimSachMuon, &QLineEdit::textChanged, this, &MuonTraSachWidget::timKiemSachMuon);
    connect(bangSachMuon, &QTableWidget::cellClicked, this, &MuonTraSachWidget::chonSachTuBangMuon);
    connect(nutMuon, &QPushButton::clicked, this, &MuonTraSachWidget::xuLyMuonSach);

    lamMoiBangSachMuon();
    return vung;
}

// ─────────────────────────────────────────────────────────────
// Tab Tra sach (stub)
// ─────────────────────────────────────────────────────────────
QWidget* MuonTraSachWidget::taoTabTra() {
    QWidget* vung = new QWidget();
    QVBoxLayout* boCuc = new QVBoxLayout(vung);
    boCuc->setContentsMargins(24, 20, 24, 20);
    boCuc->setSpacing(12);

    QLabel* nhanTieuDe = new QLabel("📥  Trả sách");
    nhanTieuDe->setStyleSheet("font-size: 16px; font-weight: bold; color: #1B5E20;");

    oTimSachTra = new QLineEdit();
    oTimSachTra->setPlaceholderText("🔍 Tìm phiếu mượn theo mã sách, người mượn...");
    oTimSachTra->setStyleSheet(styleONhap());

    bangSachTra = new QTableWidget();
    bangSachTra->setColumnCount(5);
    bangSachTra->setHorizontalHeaderLabels({"Mã sách", "Mã người mượn", "Ngày mượn", "Hạn trả", "Trạng thái"});
    bangSachTra->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    bangSachTra->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bangSachTra->setSelectionBehavior(QAbstractItemView::SelectRows);
    bangSachTra->verticalHeader()->setVisible(false);
    bangSachTra->setStyleSheet(styleTable());

    QGridLayout* luoi = new QGridLayout();
    oMaPhieuTra  = new QLineEdit(); oMaPhieuTra->setPlaceholderText("Mã sách trả");   oMaPhieuTra->setReadOnly(true);  oMaPhieuTra->setStyleSheet(styleONhap());
    oTenSachTra  = new QLineEdit(); oTenSachTra->setPlaceholderText("Tên sách");      oTenSachTra->setReadOnly(true);  oTenSachTra->setStyleSheet(styleONhap());
    oMaNguoiTra  = new QLineEdit(); oMaNguoiTra->setPlaceholderText("Mã người trả");  oMaNguoiTra->setReadOnly(true);  oMaNguoiTra->setStyleSheet(styleONhap());
    oTenNguoiTra = new QLineEdit(); oTenNguoiTra->setPlaceholderText("Tên người trả");oTenNguoiTra->setReadOnly(true); oTenNguoiTra->setStyleSheet(styleONhap());
    oHanTra      = new QLineEdit(); oHanTra->setPlaceholderText("Hạn trả");           oHanTra->setReadOnly(true);      oHanTra->setStyleSheet(styleONhap());
    nhanTienPhat = new QLabel("Tiền phạt: 0 VNĐ");
    nhanTienPhat->setStyleSheet("font-size: 14px; font-weight: bold; color: #B71C1C;");

    luoi->addWidget(new QLabel("Mã sách:"),     0, 0); luoi->addWidget(oMaPhieuTra,  0, 1);
    luoi->addWidget(new QLabel("Tên sách:"),    0, 2); luoi->addWidget(oTenSachTra,  0, 3);
    luoi->addWidget(new QLabel("Mã người trả:"),1, 0); luoi->addWidget(oMaNguoiTra,  1, 1);
    luoi->addWidget(new QLabel("Tên người trả:"),1,2); luoi->addWidget(oTenNguoiTra, 1, 3);
    luoi->addWidget(new QLabel("Hạn trả:"),     2, 0); luoi->addWidget(oHanTra,      2, 1);
    luoi->addWidget(nhanTienPhat,               2, 2, 1, 2);

    nutTra = new QPushButton("📥  Xác nhận trả sách");
    nutTra->setCursor(Qt::PointingHandCursor);
    nutTra->setFixedHeight(42);
    nutTra->setStyleSheet(styleNut("#2E7D32"));

    nhanThongBaoTra = new QLabel("");
    nhanThongBaoTra->setAlignment(Qt::AlignCenter);
    nhanThongBaoTra->setStyleSheet("font-size: 13px;");

    boCuc->addWidget(nhanTieuDe);
    boCuc->addWidget(oTimSachTra);
    boCuc->addWidget(bangSachTra, 1);
    boCuc->addLayout(luoi);
    boCuc->addWidget(nutTra);
    boCuc->addWidget(nhanThongBaoTra);

    connect(oTimSachTra, &QLineEdit::textChanged, this, &MuonTraSachWidget::timKiemSachTra);
    connect(bangSachTra, &QTableWidget::cellClicked, this, &MuonTraSachWidget::chonSachTuBangTra);
    connect(nutTra, &QPushButton::clicked, this, &MuonTraSachWidget::xuLyTraSach);

    lamMoiBangSachTra();
    return vung;
}

// ─────────────────────────────────────────────────────────────
// Chuyen tab
// ─────────────────────────────────────────────────────────────
void MuonTraSachWidget::chuyenTabMuon() {
    vungNoi->setCurrentIndex(0);
    nutTabMuon->setStyleSheet(styleTab(true));
    nutTabTra->setStyleSheet(styleTab(false));
    lamMoiBangSachMuon();
}

void MuonTraSachWidget::chuyenTabTra() {
    vungNoi->setCurrentIndex(1);
    nutTabMuon->setStyleSheet(styleTab(false));
    nutTabTra->setStyleSheet(styleTab(true));
    lamMoiBangSachTra();
}

// ─────────────────────────────────────────────────────────────
// Lam moi bang sach muon
// ─────────────────────────────────────────────────────────────
void MuonTraSachWidget::lamMoiBangSachMuon(const QString& tuKhoa) {
    if (!bangSachMuon) return;
    bangSachMuon->setRowCount(0);
    auto& books = quanLy.getBooks();
    for (const auto& book : books) {
        if (book.getAvailable() <= 0) continue;
        QString ten  = QString::fromStdString(book.getTitle());
        QString ma   = QString::fromStdString(book.getId());
        QString tacGia = QString::fromStdString(book.getAuthor());
        if (!tuKhoa.isEmpty() &&
            !ten.toLower().contains(tuKhoa.toLower()) &&
            !ma.toLower().contains(tuKhoa.toLower()))
            continue;
        int hang = bangSachMuon->rowCount();
        bangSachMuon->insertRow(hang);
        bangSachMuon->setItem(hang, 0, new QTableWidgetItem(ma));
        bangSachMuon->setItem(hang, 1, new QTableWidgetItem(ten));
        bangSachMuon->setItem(hang, 2, new QTableWidgetItem(tacGia));
        bangSachMuon->setItem(hang, 3, new QTableWidgetItem(QString::number(book.getAvailable())));
    }
}

// ─────────────────────────────────────────────────────────────
// Lam moi bang sach tra
// ─────────────────────────────────────────────────────────────
void MuonTraSachWidget::lamMoiBangSachTra(const QString& tuKhoa) {
    if (!bangSachTra) return;
    bangSachTra->setRowCount(0);
    auto danhSach = quanLy.getBorrowingList();
    for (const auto& info : danhSach) {
        QString maSach   = QString::fromStdString(info.bookId);
        QString maNguoi  = QString::fromStdString(info.borrowerId);
        QString ngayMuon = QString::fromStdString(info.borrowDate.toString());
        QString hanTra   = QString::fromStdString(info.dueDate.toString());
        if (!tuKhoa.isEmpty() &&
            !maSach.toLower().contains(tuKhoa.toLower()) &&
            !maNguoi.toLower().contains(tuKhoa.toLower()))
            continue;
        int hang = bangSachTra->rowCount();
        bangSachTra->insertRow(hang);
        bangSachTra->setItem(hang, 0, new QTableWidgetItem(maSach));
        bangSachTra->setItem(hang, 1, new QTableWidgetItem(maNguoi));
        bangSachTra->setItem(hang, 2, new QTableWidgetItem(ngayMuon));
        bangSachTra->setItem(hang, 3, new QTableWidgetItem(hanTra));
        bangSachTra->setItem(hang, 4, new QTableWidgetItem("Đang mượn"));
    }
}

// ─────────────────────────────────────────────────────────────
// Xu ly muon sach
// ─────────────────────────────────────────────────────────────
void MuonTraSachWidget::xuLyMuonSach() {
    QString maSach  = oMaSachMuon  ? oMaSachMuon->text().trimmed()  : "";
    QString maNguoi = oMaNguoiMuon ? oMaNguoiMuon->text().trimmed() : "";

    if (maSach.isEmpty() || maNguoi.isEmpty()) {
        hienThiThongBao(nhanThongBaoMuon, "⚠️  Vui lòng chọn sách và nhập mã người mượn.", true);
        return;
    }

    std::string thongBao;
    bool ketQua = quanLy.borrowBook(maSach.toStdString(), maNguoi.toStdString(), thongBao);

    if (ketQua) {
        hienThiThongBao(nhanThongBaoMuon, "✅  " + QString::fromStdString(thongBao), false);
        lamSachFormMuon();
        lamMoiBangSachMuon();
    } else {
        hienThiThongBao(nhanThongBaoMuon, "❌  " + QString::fromStdString(thongBao), true);
    }
}

// ─────────────────────────────────────────────────────────────
// Xu ly tra sach
// ─────────────────────────────────────────────────────────────
void MuonTraSachWidget::xuLyTraSach() {
    QString maSach  = oMaPhieuTra ? oMaPhieuTra->text().trimmed() : "";
    QString maNguoi = oMaNguoiTra ? oMaNguoiTra->text().trimmed() : "";

    if (maSach.isEmpty() || maNguoi.isEmpty()) {
        hienThiThongBao(nhanThongBaoTra, "⚠️  Vui lòng chọn phiếu mượn cần trả.", true);
        return;
    }

    double tienPhat = 0.0;
    bool ketQua = quanLy.returnBook(maSach.toStdString(), maNguoi.toStdString(), tienPhat);

    if (ketQua) {
        QString thongBao = "✅  Trả sách thành công!";
        if (tienPhat > 0)
            thongBao += QString("  Tiền phạt: %1 VNĐ").arg(tienPhat, 0, 'f', 0);
        hienThiThongBao(nhanThongBaoTra, thongBao, false);
        lamSachFormTra();
        lamMoiBangSachTra();
    } else {
        hienThiThongBao(nhanThongBaoTra, "❌  Không tìm thấy phiếu mượn phù hợp.", true);
    }
}

// ─────────────────────────────────────────────────────────────
// Tim kiem
// ─────────────────────────────────────────────────────────────
void MuonTraSachWidget::timKiemSachMuon(const QString& tuKhoa) {
    lamMoiBangSachMuon(tuKhoa);
}

void MuonTraSachWidget::timKiemSachTra(const QString& tuKhoa) {
    lamMoiBangSachTra(tuKhoa);
}

// ─────────────────────────────────────────────────────────────
// Chon sach tu bang
// ─────────────────────────────────────────────────────────────
void MuonTraSachWidget::chonSachTuBangMuon(int hang, int /*cot*/) {
    if (!bangSachMuon || hang < 0) return;
    QString maSach = bangSachMuon->item(hang, 0) ? bangSachMuon->item(hang, 0)->text() : "";
    QString tenSach = bangSachMuon->item(hang, 1) ? bangSachMuon->item(hang, 1)->text() : "";
    if (oMaSachMuon)  oMaSachMuon->setText(maSach);
    if (oTenSachMuon) oTenSachMuon->setText(tenSach);
}

void MuonTraSachWidget::chonSachTuBangTra(int hang, int /*cot*/) {
    if (!bangSachTra || hang < 0) return;
    QString maSach  = bangSachTra->item(hang, 0) ? bangSachTra->item(hang, 0)->text() : "";
    QString maNguoi = bangSachTra->item(hang, 1) ? bangSachTra->item(hang, 1)->text() : "";
    QString hanTra  = bangSachTra->item(hang, 3) ? bangSachTra->item(hang, 3)->text() : "";
    if (oMaPhieuTra) oMaPhieuTra->setText(maSach);
    if (oMaNguoiTra) oMaNguoiTra->setText(maNguoi);
    if (oHanTra)     oHanTra->setText(hanTra);
}

// ─────────────────────────────────────────────────────────────
// Hien thi thong bao
// ─────────────────────────────────────────────────────────────
void MuonTraSachWidget::hienThiThongBao(QLabel* nhan, const QString& msg, bool loi) {
    if (!nhan) return;
    nhan->setText(msg);
    nhan->setStyleSheet(loi
        ? "font-size: 13px; color: #B71C1C; padding: 6px;"
        : "font-size: 13px; color: #1B5E20; padding: 6px;");
}

void MuonTraSachWidget::xoaThongBao(QLabel* nhan) {
    if (nhan) nhan->clear();
}

// ─────────────────────────────────────────────────────────────
// Lam sach form
// ─────────────────────────────────────────────────────────────
void MuonTraSachWidget::lamSachFormMuon() {
    if (oMaSachMuon)  oMaSachMuon->clear();
    if (oTenSachMuon) oTenSachMuon->clear();
    if (oMaNguoiMuon) oMaNguoiMuon->clear();
    if (oTenNguoiMuon)oTenNguoiMuon->clear();
    xoaThongBao(nhanThongBaoMuon);
}

void MuonTraSachWidget::lamSachFormTra() {
    if (oMaPhieuTra)  oMaPhieuTra->clear();
    if (oTenSachTra)  oTenSachTra->clear();
    if (oMaNguoiTra)  oMaNguoiTra->clear();
    if (oTenNguoiTra) oTenNguoiTra->clear();
    if (oHanTra)      oHanTra->clear();
    if (nhanTienPhat) nhanTienPhat->setText("Tiền phạt: 0 VNĐ");
    xoaThongBao(nhanThongBaoTra);
}

// ─────────────────────────────────────────────────────────────
// Lay ngay hom nay
// ─────────────────────────────────────────────────────────────
QString MuonTraSachWidget::layNgayHomNay() {
    return QDateTime::currentDateTime().toString("dd/MM/yyyy");
}

// ─────────────────────────────────────────────────────────────
// Style helpers
// ─────────────────────────────────────────────────────────────
QString MuonTraSachWidget::styleTab(bool active) {
    if (active)
        return "QPushButton { background-color: #E65100; color: white;"
               "border: none; border-radius: 6px; padding: 6px 16px;"
               "font-size: 13px; font-weight: bold; }";
    return "QPushButton { background-color: transparent; color: #4B5563;"
           "border: none; border-radius: 6px; padding: 6px 16px; font-size: 13px; }"
           "QPushButton:hover { background-color: #FFF3E0; color: #E65100; }";
}

QString MuonTraSachWidget::styleNut(const QString& mauChinh) {
    return QString("QPushButton { background-color: %1; color: white;"
                   "border: none; border-radius: 8px; font-size: 14px; font-weight: bold; }"
                   "QPushButton:hover { opacity: 0.85; }").arg(mauChinh);
}

QString MuonTraSachWidget::styleONhap() {
    return "QLineEdit { border: 1px solid #D1D5DB; border-radius: 6px;"
           "padding: 8px 12px; font-size: 13px; background: white; }"
           "QLineEdit:focus { border-color: #E65100; }";
}

QString MuonTraSachWidget::styleTable() {
    return "QTableWidget { background-color: white; border: 1px solid #E5E7EB;"
           "border-radius: 8px; gridline-color: #F3F4F6; font-size: 13px; }"
           "QHeaderView::section { background-color: #E65100; color: white;"
           "padding: 10px; font-weight: bold; font-size: 13px; border: none; }"
           "QTableWidget::item { padding: 8px; color: #374151; }"
           "QTableWidget::item:selected { background-color: #FFF3E0; color: #E65100; }";
}
