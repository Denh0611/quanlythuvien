#include "ui/ThongKeBaoCaoWidget.h"
#include "services/ReportGenerator.h"
#include <QHeaderView>
#include <QDateTime>
#include <QStandardPaths>
#include <QDir>
#include <exception>

ThongKeBaoCaoWidget::ThongKeBaoCaoWidget(LibraryManager& manager, QWidget* cha)
    : QWidget(cha), quanLy(manager)
{
    thietLapGiaoDien();
    // Dang ky lam Observer cua LibraryManager
    // -> moi khi co thao tac them/xoa/muon/tra sach, widget se tu cap nhat
    quanLy.attach(this);
}

ThongKeBaoCaoWidget::~ThongKeBaoCaoWidget() {
    // Huy dang ky khi widget bi destroy, tranh dangling pointer
    quanLy.detach(this);
}

// Goi tu dong boi LibraryManager::notifyObservers()
// sau moi thao tac thay doi du lieu
void ThongKeBaoCaoWidget::update() {
    // Chi lam moi tab dang hien thi, khong lam moi ca 4 tab
    // -> hieu nang tot hon
    int chiSoHienTai = vungNoi ? vungNoi->currentIndex() : 0;
    switch (chiSoHienTai) {
        case 0: capNhatTongQuan();     break;
        case 1: capNhatBangDangMuon(); break;
        case 2: capNhatBangQuaHan();   break;
        default: break;
    }
}

// ─────────────────────────────────────────────────────────────
// Thiết lập giao diện chính
// ─────────────────────────────────────────────────────────────
void ThongKeBaoCaoWidget::thietLapGiaoDien() {
    QVBoxLayout* boCucChinh = new QVBoxLayout(this);
    boCucChinh->setContentsMargins(0, 0, 0, 0);
    boCucChinh->setSpacing(0);

    // ── Thanh tiêu đề ──────────────────────────────────────────
    QWidget* thanhTieuDe = new QWidget(this);
    thanhTieuDe->setFixedHeight(70);
    thanhTieuDe->setStyleSheet(
        "background: qlineargradient(x1:0, y1:0, x2:1, y2:0,"
        "  stop:0 #1565C0, stop:1 #0D47A1);"
    );

    QHBoxLayout* boCucTieuDe = new QHBoxLayout(thanhTieuDe);
    boCucTieuDe->setContentsMargins(24, 0, 24, 0);

    QLabel* nhanIcon = new QLabel("📊", thanhTieuDe);
    nhanIcon->setStyleSheet("font-size: 28px; background: transparent;");

    QLabel* nhanTieuDe = new QLabel("Thống Kê & Báo Cáo", thanhTieuDe);
    nhanTieuDe->setStyleSheet(
        "color: white; font-size: 20px; font-weight: bold;"
        "background: transparent;"
    );

    QPushButton* nutLamMoi = new QPushButton("🔄  Làm mới", thanhTieuDe);
    nutLamMoi->setCursor(Qt::PointingHandCursor);
    nutLamMoi->setStyleSheet(
        "QPushButton {"
        "  background-color: rgba(255,255,255,0.15);"
        "  color: white;"
        "  border: 1px solid rgba(255,255,255,0.4);"
        "  border-radius: 6px;"
        "  padding: 6px 16px;"
        "  font-size: 13px;"
        "}"
        "QPushButton:hover {"
        "  background-color: rgba(255,255,255,0.25);"
        "}"
    );

    boCucTieuDe->addWidget(nhanIcon);
    boCucTieuDe->addWidget(nhanTieuDe);
    boCucTieuDe->addStretch();
    boCucTieuDe->addWidget(nutLamMoi);

    // ── Thanh tab ──────────────────────────────────────────────
    QWidget* thanhTab = new QWidget(this);
    thanhTab->setFixedHeight(50);
    thanhTab->setStyleSheet("background-color: #FFFFFF; border-bottom: 2px solid #E5E7EB;");

    QHBoxLayout* boCucTab = new QHBoxLayout(thanhTab);
    boCucTab->setContentsMargins(16, 0, 16, 0);
    boCucTab->setSpacing(4);

    nutTabTongQuan   = new QPushButton("📋  Tổng Quan",         thanhTab);
    nutTabDangMuon   = new QPushButton("📖  Đang Mượn",         thanhTab);
    nutTabQuaHan     = new QPushButton("⚠️  Quá Hạn",          thanhTab);
    nutTabXuatBaoCao = new QPushButton("📤  Xuất Báo Cáo",      thanhTab);

    for (QPushButton* nut : {nutTabTongQuan, nutTabDangMuon, nutTabQuaHan, nutTabXuatBaoCao}) {
        nut->setCursor(Qt::PointingHandCursor);
        nut->setFixedHeight(36);
        nut->setStyleSheet(styleTab(false));
        boCucTab->addWidget(nut);
    }
    boCucTab->addStretch();
    nutTabTongQuan->setStyleSheet(styleTab(true));   // tab mặc định

    // ── Vùng nội dung (StackedWidget) ─────────────────────────
    vungNoi = new QStackedWidget(this);
    vungNoi->setStyleSheet("background-color: #F3F4F6;");
    vungNoi->addWidget(taoTabTongQuan());
    vungNoi->addWidget(taoTabDangMuon());
    vungNoi->addWidget(taoTabQuaHan());
    vungNoi->addWidget(taoTabXuatBaoCao());

    boCucChinh->addWidget(thanhTieuDe);
    boCucChinh->addWidget(thanhTab);
    boCucChinh->addWidget(vungNoi, 1);

    // ── Kết nối tín hiệu ──────────────────────────────────────
    connect(nutTabTongQuan,   &QPushButton::clicked, this, &ThongKeBaoCaoWidget::chuyenTabTongQuan);
    connect(nutTabDangMuon,   &QPushButton::clicked, this, &ThongKeBaoCaoWidget::chuyenTabDangMuon);
    connect(nutTabQuaHan,     &QPushButton::clicked, this, &ThongKeBaoCaoWidget::chuyenTabQuaHan);
    connect(nutTabXuatBaoCao, &QPushButton::clicked, this, &ThongKeBaoCaoWidget::chuyenTabXuatBaoCao);
    connect(nutLamMoi,        &QPushButton::clicked, this, &ThongKeBaoCaoWidget::lamMoiDuLieu);

    // Load dữ liệu lần đầu
    capNhatTongQuan();
}

// ─────────────────────────────────────────────────────────────
// Tạo các thẻ thống kê nhỏ
// ─────────────────────────────────────────────────────────────
QWidget* ThongKeBaoCaoWidget::taoTheThongKe(const QString& tieuDe, const QString& giaTri,
                                             const QString& bieuTuong, const QString& mauNen) {
    QFrame* the = new QFrame();
    the->setFrameShape(QFrame::NoFrame);
    the->setStyleSheet(
        QString("QFrame {"
                "  background-color: %1;"
                "  border-radius: 12px;"
                "  min-width: 160px;"
                "  min-height: 110px;"
                "}").arg(mauNen)
    );

    QVBoxLayout* boCuc = new QVBoxLayout(the);
    boCuc->setContentsMargins(18, 14, 18, 14);
    boCuc->setSpacing(6);

    QLabel* nhanIcon = new QLabel(bieuTuong);
    nhanIcon->setStyleSheet("font-size: 26px; background: transparent; color: white;");

    QLabel* nhanGiaTri = new QLabel(giaTri);
    nhanGiaTri->setStyleSheet(
        "font-size: 26px; font-weight: bold; color: white; background: transparent;"
    );
    nhanGiaTri->setObjectName("label_value_" + tieuDe);

    QLabel* nhanTieuDe = new QLabel(tieuDe);
    nhanTieuDe->setStyleSheet(
        "font-size: 12px; color: rgba(255,255,255,0.85); background: transparent;"
    );
    nhanTieuDe->setWordWrap(true);

    boCuc->addWidget(nhanIcon);
    boCuc->addWidget(nhanGiaTri);
    boCuc->addWidget(nhanTieuDe);

    return the;
}

// ─────────────────────────────────────────────────────────────
// Tab 0: Tổng quan
// ─────────────────────────────────────────────────────────────
QWidget* ThongKeBaoCaoWidget::taoTabTongQuan() {
    QScrollArea* cuon = new QScrollArea();
    cuon->setWidgetResizable(true);
    cuon->setFrameShape(QFrame::NoFrame);
    cuon->setStyleSheet("QScrollArea { background-color: #F3F4F6; border: none; }");

    QWidget* vung = new QWidget();
    vung->setStyleSheet("background-color: #F3F4F6;");
    QVBoxLayout* boCuc = new QVBoxLayout(vung);
    boCuc->setContentsMargins(28, 24, 28, 24);
    boCuc->setSpacing(20);

    // Tiêu đề phần
    QLabel* nhanPhanTieuDe = new QLabel("📊  Số liệu tổng hợp thư viện");
    nhanPhanTieuDe->setStyleSheet(
        "font-size: 16px; font-weight: bold; color: #1F2937; background: transparent;"
    );

    // Grid thẻ thống kê
    QGridLayout* luoi = new QGridLayout();
    luoi->setSpacing(16);

    // Tạo thẻ với placeholder – sẽ cập nhật sau
    QWidget* theTongSach   = taoTheThongKe("Tổng số đầu sách",   "...", "📚", "#1565C0");
    QWidget* theSachCoSan  = taoTheThongKe("Sách còn trong kho", "...", "✅", "#2E7D32");
    QWidget* theDangMuon   = taoTheThongKe("Sách đang được mượn","...", "📖", "#E65100");
    QWidget* theNguoiMuon  = taoTheThongKe("Người đang mượn",    "...", "👥", "#6A1B9A");
    QWidget* theTopMuon    = taoTheThongKe("Người mượn nhiều nhất","...", "🏆", "#00695C");
    QWidget* theTienPhat   = taoTheThongKe("Tổng tiền phạt thu", "...", "💰", "#B71C1C");

    // Lưu label để cập nhật sau
    nhanTongSach  = theTongSach  ->findChild<QLabel*>("label_value_Tổng số đầu sách");
    nhanSachCoSan = theSachCoSan ->findChild<QLabel*>("label_value_Sách còn trong kho");
    nhanDangMuon  = theDangMuon  ->findChild<QLabel*>("label_value_Sách đang được mượn");
    nhanNguoiMuon = theNguoiMuon ->findChild<QLabel*>("label_value_Người đang mượn");
    nhanTopMuon   = theTopMuon   ->findChild<QLabel*>("label_value_Người mượn nhiều nhất");
    nhanTienPhat  = theTienPhat  ->findChild<QLabel*>("label_value_Tổng tiền phạt thu");

    luoi->addWidget(theTongSach,   0, 0);
    luoi->addWidget(theSachCoSan,  0, 1);
    luoi->addWidget(theDangMuon,   0, 2);
    luoi->addWidget(theNguoiMuon,  1, 0);
    luoi->addWidget(theTopMuon,    1, 1);
    luoi->addWidget(theTienPhat,   1, 2);

    boCuc->addWidget(nhanPhanTieuDe);
    boCuc->addLayout(luoi);
    boCuc->addStretch();

    cuon->setWidget(vung);
    return cuon;
}

// ─────────────────────────────────────────────────────────────
// Tab 1: Danh sách đang mượn
// ─────────────────────────────────────────────────────────────
QWidget* ThongKeBaoCaoWidget::taoTabDangMuon() {
    QWidget* vung = new QWidget();
    QVBoxLayout* boCuc = new QVBoxLayout(vung);
    boCuc->setContentsMargins(24, 20, 24, 20);
    boCuc->setSpacing(12);

    QLabel* nhanTieuDe = new QLabel("📖  Danh sách sách đang được mượn");
    nhanTieuDe->setStyleSheet("font-size: 16px; font-weight: bold; color: #1F2937;");

    bangDangMuon = new QTableWidget();
    bangDangMuon->setColumnCount(4);
    bangDangMuon->setHorizontalHeaderLabels({"Mã sách", "SĐT người mượn", "Ngày mượn", "Hạn trả"});
    bangDangMuon->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    bangDangMuon->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bangDangMuon->setSelectionBehavior(QAbstractItemView::SelectRows);
    bangDangMuon->setAlternatingRowColors(true);
    bangDangMuon->verticalHeader()->setVisible(false);
    bangDangMuon->setStyleSheet(styleTable());

    boCuc->addWidget(nhanTieuDe);
    boCuc->addWidget(bangDangMuon, 1);
    return vung;
}

// ─────────────────────────────────────────────────────────────
// Tab 2: Sách quá hạn
// ─────────────────────────────────────────────────────────────
QWidget* ThongKeBaoCaoWidget::taoTabQuaHan() {
    QWidget* vung = new QWidget();
    QVBoxLayout* boCuc = new QVBoxLayout(vung);
    boCuc->setContentsMargins(24, 20, 24, 20);
    boCuc->setSpacing(12);

    QLabel* nhanTieuDe = new QLabel("⚠️  Danh sách sách quá hạn chưa trả");
    nhanTieuDe->setStyleSheet("font-size: 16px; font-weight: bold; color: #B71C1C;");

    bangQuaHan = new QTableWidget();
    bangQuaHan->setColumnCount(4);
    bangQuaHan->setHorizontalHeaderLabels({"Mã sách", "SĐT người mượn", "Hạn trả", "Số ngày quá hạn"});
    bangQuaHan->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    bangQuaHan->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bangQuaHan->setSelectionBehavior(QAbstractItemView::SelectRows);
    bangQuaHan->setAlternatingRowColors(true);
    bangQuaHan->verticalHeader()->setVisible(false);
    bangQuaHan->setStyleSheet(styleTable());

    boCuc->addWidget(nhanTieuDe);
    boCuc->addWidget(bangQuaHan, 1);
    return vung;
}

// ─────────────────────────────────────────────────────────────
// Tab 3: Xuất báo cáo
// ─────────────────────────────────────────────────────────────
QWidget* ThongKeBaoCaoWidget::taoTabXuatBaoCao() {
    QScrollArea* cuon = new QScrollArea();
    cuon->setWidgetResizable(true);
    cuon->setFrameShape(QFrame::NoFrame);
    cuon->setStyleSheet("QScrollArea { background-color: #F3F4F6; border: none; }");

    QWidget* vung = new QWidget();
    vung->setStyleSheet("background-color: #F3F4F6;");
    QVBoxLayout* boCuc = new QVBoxLayout(vung);
    boCuc->setContentsMargins(40, 40, 40, 40);
    boCuc->setSpacing(20);
    boCuc->setAlignment(Qt::AlignTop | Qt::AlignHCenter);

    // Card trung tâm
    QFrame* card = new QFrame();
    card->setStyleSheet(
        "QFrame {"
        "  background-color: white;"
        "  border-radius: 16px;"
        "  border: 1px solid #E5E7EB;"
        "  max-width: 560px;"
        "}"
    );
    card->setMaximumWidth(560);

    QVBoxLayout* boCucCard = new QVBoxLayout(card);
    boCucCard->setContentsMargins(36, 32, 36, 32);
    boCucCard->setSpacing(16);
    boCucCard->setAlignment(Qt::AlignTop);

    QLabel* nhanIcon = new QLabel("📤", card);
    nhanIcon->setStyleSheet("font-size: 48px; background: transparent;");
    nhanIcon->setAlignment(Qt::AlignCenter);

    QLabel* nhanTieuDe = new QLabel("Xuất báo cáo thư viện", card);
    nhanTieuDe->setStyleSheet(
        "font-size: 20px; font-weight: bold; color: #1F2937; background: transparent;"
    );
    nhanTieuDe->setAlignment(Qt::AlignCenter);

    QLabel* nhanMoTa = new QLabel(
        "Xuất toàn bộ thống kê thư viện ra file văn bản (.txt),\n"
        "bao gồm: danh sách đang mượn, sách quá hạn và các số liệu tổng hợp.",
        card
    );
    nhanMoTa->setStyleSheet(
        "font-size: 13px; color: #6B7280; line-height: 1.6; background: transparent;"
    );
    nhanMoTa->setAlignment(Qt::AlignCenter);
    nhanMoTa->setWordWrap(true);

    QFrame* duongKe = new QFrame(card);
    duongKe->setFrameShape(QFrame::HLine);
    duongKe->setStyleSheet("color: #E5E7EB; background-color: #E5E7EB; max-height: 1px;");

    // Thông tin nội dung báo cáo
    QLabel* nhanNoidung = new QLabel("Báo cáo bao gồm:", card);
    nhanNoidung->setStyleSheet("font-size: 14px; font-weight: bold; color: #374151; background: transparent;");

    QStringList danhSachMucBaoCao = {
        "✅  Danh sách sách đang được mượn",
        "⚠️  Danh sách sách quá hạn",
        "📚  Tổng số sách / sách có sẵn / đang mượn",
        "👥  Số người đang mượn sách",
        "🏆  Người mượn sách nhiều nhất",
        "💰  Tổng số tiền phạt đã thu"
    };
    for (const QString& muc : danhSachMucBaoCao) {
        QLabel* nhanMuc = new QLabel(muc, card);
        nhanMuc->setStyleSheet("font-size: 13px; color: #4B5563; background: transparent; padding: 2px 0;");
        boCucCard->addWidget(nhanMuc);
    }

    QPushButton* nutXuat = new QPushButton("📥  Xuất báo cáo ra file .txt", card);
    nutXuat->setCursor(Qt::PointingHandCursor);
    nutXuat->setFixedHeight(46);
    nutXuat->setStyleSheet(styleNut("#1565C0"));

    boCucCard->insertWidget(0, nhanIcon);
    boCucCard->insertWidget(1, nhanTieuDe);
    boCucCard->insertWidget(2, nhanMoTa);
    boCucCard->insertWidget(3, duongKe);
    boCucCard->insertWidget(4, nhanNoidung);
    // danh sách mục đã được addWidget vào boCucCard
    boCucCard->addSpacing(8);
    boCucCard->addWidget(nutXuat);

    connect(nutXuat, &QPushButton::clicked, this, &ThongKeBaoCaoWidget::xuLyXuatBaoCao);

    boCuc->addWidget(card, 0, Qt::AlignHCenter);
    cuon->setWidget(vung);
    return cuon;
}

// ─────────────────────────────────────────────────────────────
// Chuyển tab
// ─────────────────────────────────────────────────────────────
void ThongKeBaoCaoWidget::chuyenTabTongQuan() {
    vungNoi->setCurrentIndex(0);
    nutTabTongQuan->setStyleSheet(styleTab(true));
    nutTabDangMuon->setStyleSheet(styleTab(false));
    nutTabQuaHan->setStyleSheet(styleTab(false));
    nutTabXuatBaoCao->setStyleSheet(styleTab(false));
    capNhatTongQuan();
}

void ThongKeBaoCaoWidget::chuyenTabDangMuon() {
    vungNoi->setCurrentIndex(1);
    nutTabTongQuan->setStyleSheet(styleTab(false));
    nutTabDangMuon->setStyleSheet(styleTab(true));
    nutTabQuaHan->setStyleSheet(styleTab(false));
    nutTabXuatBaoCao->setStyleSheet(styleTab(false));
    capNhatBangDangMuon();
}

void ThongKeBaoCaoWidget::chuyenTabQuaHan() {
    vungNoi->setCurrentIndex(2);
    nutTabTongQuan->setStyleSheet(styleTab(false));
    nutTabDangMuon->setStyleSheet(styleTab(false));
    nutTabQuaHan->setStyleSheet(styleTab(true));
    nutTabXuatBaoCao->setStyleSheet(styleTab(false));
    capNhatBangQuaHan();
}

void ThongKeBaoCaoWidget::chuyenTabXuatBaoCao() {
    vungNoi->setCurrentIndex(3);
    nutTabTongQuan->setStyleSheet(styleTab(false));
    nutTabDangMuon->setStyleSheet(styleTab(false));
    nutTabQuaHan->setStyleSheet(styleTab(false));
    nutTabXuatBaoCao->setStyleSheet(styleTab(true));
}

// ─────────────────────────────────────────────────────────────
// Cập nhật dữ liệu
// ─────────────────────────────────────────────────────────────
void ThongKeBaoCaoWidget::capNhatTongQuan() {
    auto stats = quanLy.getStatistics();

    if (nhanTongSach)
        nhanTongSach->setText(QString::number(stats.totalBooks));
    if (nhanSachCoSan)
        nhanSachCoSan->setText(QString::number(stats.totalAvailable));
    if (nhanDangMuon)
        nhanDangMuon->setText(QString::number(stats.totalBorrowed));
    if (nhanNguoiMuon)
        nhanNguoiMuon->setText(QString::number(stats.activeBorrowers));
    if (nhanTopMuon)
        nhanTopMuon->setText(QString::fromStdString(stats.topBorrower));
    if (nhanTienPhat)
        nhanTienPhat->setText(QString::number(stats.totalFine, 'f', 0) + " VNĐ");
}

void ThongKeBaoCaoWidget::capNhatBangDangMuon() {
    auto& danhSachDocGia = quanLy.getBorrowers();
    bangDangMuon->setRowCount(0);

    for (const auto& docGia : danhSachDocGia) {
        for (const auto& info : docGia.getBorrowingHistory()) {
            if (info.isReturned()) continue;
            int hang = bangDangMuon->rowCount();
            bangDangMuon->insertRow(hang);
            bangDangMuon->setItem(hang, 0, new QTableWidgetItem(QString::fromStdString(info.bookId)));
            bangDangMuon->setItem(hang, 1, new QTableWidgetItem(QString::fromStdString(docGia.getPhone())));
            bangDangMuon->setItem(hang, 2, new QTableWidgetItem(QString::fromStdString(info.borrowDate.toString())));
            bangDangMuon->setItem(hang, 3, new QTableWidgetItem(QString::fromStdString(info.dueDate.toString())));
        }
    }

    if (bangDangMuon->rowCount() == 0) {
        bangDangMuon->insertRow(0);
        QTableWidgetItem* item = new QTableWidgetItem("Hiện không có sách nào đang được mượn.");
        item->setTextAlignment(Qt::AlignCenter);
        bangDangMuon->setItem(0, 0, item);
        bangDangMuon->setSpan(0, 0, 1, 4);
    }
}

void ThongKeBaoCaoWidget::capNhatBangQuaHan() {
    auto& danhSachDocGia = quanLy.getBorrowers();
    bangQuaHan->setRowCount(0);

    Date homNay = Date::today();

    for (const auto& docGia : danhSachDocGia) {
        for (const auto& info : docGia.getBorrowingHistory()) {
            if (info.isReturned()) continue;
            if (!(homNay > info.dueDate)) continue;

            int hang = bangQuaHan->rowCount();
            bangQuaHan->insertRow(hang);

            int soNgayQuaHan = info.dueDate.daysBetween(homNay);

            QTableWidgetItem* itemMaSach = new QTableWidgetItem(QString::fromStdString(info.bookId));
            QTableWidgetItem* itemMaNguoi = new QTableWidgetItem(QString::fromStdString(docGia.getPhone()));
            QTableWidgetItem* itemHanTra = new QTableWidgetItem(QString::fromStdString(info.dueDate.toString()));
            QTableWidgetItem* itemSoNgay = new QTableWidgetItem(QString::number(soNgayQuaHan) + " ngày");

            // Tô đỏ hàng quá hạn
            QColor mauDo(255, 235, 235);
            for (QTableWidgetItem* it : {itemMaSach, itemMaNguoi, itemHanTra, itemSoNgay}) {
                it->setBackground(mauDo);
                it->setForeground(QColor("#B71C1C"));
            }

            bangQuaHan->setItem(hang, 0, itemMaSach);
            bangQuaHan->setItem(hang, 1, itemMaNguoi);
            bangQuaHan->setItem(hang, 2, itemHanTra);
            bangQuaHan->setItem(hang, 3, itemSoNgay);
        }
    }

    if (bangQuaHan->rowCount() == 0) {
        bangQuaHan->insertRow(0);
        QTableWidgetItem* item = new QTableWidgetItem("✅  Không có sách nào quá hạn.");
        item->setTextAlignment(Qt::AlignCenter);
        item->setForeground(QColor("#2E7D32"));
        bangQuaHan->setItem(0, 0, item);
        bangQuaHan->setSpan(0, 0, 1, 4);
    }
}

void ThongKeBaoCaoWidget::lamMoiDuLieu() {
    int chiSoHienTai = vungNoi->currentIndex();
    switch (chiSoHienTai) {
        case 0: capNhatTongQuan();    break;
        case 1: capNhatBangDangMuon(); break;
        case 2: capNhatBangQuaHan();   break;
        default: break;
    }
}

// ─────────────────────────────────────────────────────────────
// Xuất báo cáo
// ─────────────────────────────────────────────────────────────
void ThongKeBaoCaoWidget::xuLyXuatBaoCao() {
    // Mặc định tên file theo ngày giờ
    QString tenMacDinh = "bao_cao_thu_vien_" +
                         QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss") + ".txt";

    // Dùng dialog không phải native để tránh lỗi crash COM/threading đã biết
    // của Qt6 (build MinGW) trên Windows khi mở hộp thoại lưu file gốc hệ điều hành.
    QString duongDan = QFileDialog::getSaveFileName(
        this,
        "Lưu báo cáo thư viện",
        QDir::homePath() + "/" + tenMacDinh,
        "Text Files (*.txt);;All Files (*)",
        nullptr,
        QFileDialog::DontUseNativeDialog
    );

    if (duongDan.isEmpty())
        return;   // Người dùng hủy

    try {
        ReportGenerator::generateReport(quanLy, duongDan.toStdString());
        QMessageBox::information(
            this,
            "Xuất báo cáo thành công",
            "✅  Báo cáo đã được lưu tại:\n" + duongDan
        );
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, "Lỗi xuất báo cáo",
            QString("Không thể tạo báo cáo:\n%1").arg(ex.what()));
    } catch (...) {
        QMessageBox::critical(this, "Lỗi xuất báo cáo",
            "Không thể tạo báo cáo do lỗi không xác định. Vui lòng kiểm tra đường dẫn lưu file.");
    }
}

// ─────────────────────────────────────────────────────────────
// Style helpers
// ─────────────────────────────────────────────────────────────
QString ThongKeBaoCaoWidget::styleTab(bool active) {
    if (active) {
        return "QPushButton {"
               "  background-color: #1565C0;"
               "  color: white;"
               "  border: none;"
               "  border-radius: 6px;"
               "  padding: 6px 16px;"
               "  font-size: 13px;"
               "  font-weight: bold;"
               "}";
    }
    return "QPushButton {"
           "  background-color: transparent;"
           "  color: #4B5563;"
           "  border: none;"
           "  border-radius: 6px;"
           "  padding: 6px 16px;"
           "  font-size: 13px;"
           "}"
           "QPushButton:hover {"
           "  background-color: #EFF6FF;"
           "  color: #1565C0;"
           "}";
}

QString ThongKeBaoCaoWidget::styleNut(const QString& mauChinh) {
    return QString(
        "QPushButton {"
        "  background-color: %1;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 8px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "  background-color: #0D47A1;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #0A2F6B;"
        "}"
    ).arg(mauChinh);
}

QString ThongKeBaoCaoWidget::styleTable() {
    return "QTableWidget {"
           "  background-color: white;"
           "  border: 1px solid #E5E7EB;"
           "  border-radius: 8px;"
           "  gridline-color: #F3F4F6;"
           "  font-size: 13px;"
           "}"
           "QHeaderView::section {"
           "  background-color: #1565C0;"
           "  color: white;"
           "  padding: 10px;"
           "  font-weight: bold;"
           "  font-size: 13px;"
           "  border: none;"
           "}"
           "QTableWidget::item {"
           "  padding: 8px;"
           "  color: #374151;"
           "}"
           "QTableWidget::item:selected {"
           "  background-color: #DBEAFE;"
           "  color: #1E40AF;"
           "}"
           "QTableWidget::item:alternate {"
           "  background-color: #F9FAFB;"
           "}";
}
