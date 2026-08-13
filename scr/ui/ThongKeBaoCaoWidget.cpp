#include "ui/ThongKeBaoCaoWidget.h"
#include <QHeaderView>
#include <QDateTime>
#include <QDate>
#include <QTime>
#include <QStandardPaths>
#include <QDir>
#include <QPrinter>
#include <QPageSize>
#include <QPageLayout>
#include <QTextDocument>
#include <exception>

ThongKeBaoCaoWidget::ThongKeBaoCaoWidget(LibraryManager& manager, QWidget* cha)
    : QWidget(cha), quanLy(manager)
{
    thietLapGiaoDien();

    quanLy.attach(this);
}

ThongKeBaoCaoWidget::~ThongKeBaoCaoWidget() {

    quanLy.detach(this);
}

void ThongKeBaoCaoWidget::update() {

    int chiSoHienTai = vungNoi ? vungNoi->currentIndex() : 0;
    switch (chiSoHienTai) {
        case 0: capNhatTongQuan();     break;
        case 1: capNhatBangDangMuon(); break;
        case 2: capNhatBangQuaHan();   break;
        default: break;
    }
}

void ThongKeBaoCaoWidget::thietLapGiaoDien() {
    QVBoxLayout* boCucChinh = new QVBoxLayout(this);
    boCucChinh->setContentsMargins(0, 0, 0, 0);
    boCucChinh->setSpacing(0);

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
    nutTabTongQuan->setStyleSheet(styleTab(true));

    vungNoi = new QStackedWidget(this);
    vungNoi->setStyleSheet("background-color: #F3F4F6;");
    vungNoi->addWidget(taoTabTongQuan());
    vungNoi->addWidget(taoTabDangMuon());
    vungNoi->addWidget(taoTabQuaHan());
    vungNoi->addWidget(taoTabXuatBaoCao());

    boCucChinh->addWidget(thanhTieuDe);
    boCucChinh->addWidget(thanhTab);
    boCucChinh->addWidget(vungNoi, 1);

    connect(nutTabTongQuan,   &QPushButton::clicked, this, &ThongKeBaoCaoWidget::chuyenTabTongQuan);
    connect(nutTabDangMuon,   &QPushButton::clicked, this, &ThongKeBaoCaoWidget::chuyenTabDangMuon);
    connect(nutTabQuaHan,     &QPushButton::clicked, this, &ThongKeBaoCaoWidget::chuyenTabQuaHan);
    connect(nutTabXuatBaoCao, &QPushButton::clicked, this, &ThongKeBaoCaoWidget::chuyenTabXuatBaoCao);
    connect(nutLamMoi,        &QPushButton::clicked, this, &ThongKeBaoCaoWidget::lamMoiDuLieu);

    capNhatTongQuan();
}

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

    QLabel* nhanPhanTieuDe = new QLabel("📊  Số liệu tổng hợp thư viện");
    nhanPhanTieuDe->setStyleSheet(
        "font-size: 16px; font-weight: bold; color: #1F2937; background: transparent;"
    );

    QGridLayout* luoi = new QGridLayout();
    luoi->setSpacing(16);

    QWidget* theTongSach   = taoTheThongKe("Tổng số đầu sách",   "...", "📚", "#1565C0");
    QWidget* theSachCoSan  = taoTheThongKe("Sách còn trong kho", "...", "✅", "#2E7D32");
    QWidget* theDangMuon   = taoTheThongKe("Sách đang được mượn","...", "📖", "#E65100");
    QWidget* theNguoiMuon  = taoTheThongKe("Người đang mượn",    "...", "👥", "#6A1B9A");
    QWidget* theTopMuon    = taoTheThongKe("Người mượn nhiều nhất","...", "🏆", "#00695C");
    QWidget* theTienPhat   = taoTheThongKe("Tổng tiền phạt thu", "...", "💰", "#B71C1C");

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

QWidget* ThongKeBaoCaoWidget::taoTabDangMuon() {
    QWidget* vung = new QWidget();
    QVBoxLayout* boCuc = new QVBoxLayout(vung);
    boCuc->setContentsMargins(24, 20, 24, 20);
    boCuc->setSpacing(12);

    QLabel* nhanTieuDe = new QLabel("📖  Danh sách sách đang được mượn");
    nhanTieuDe->setStyleSheet("font-size: 16px; font-weight: bold; color: #1F2937;");

    bangDangMuon = new QTableWidget();
    bangDangMuon->setColumnCount(5);
    bangDangMuon->setHorizontalHeaderLabels({"Mã sách", "Tên người mượn", "SĐT người mượn", "Ngày mượn", "Hạn trả"});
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

QWidget* ThongKeBaoCaoWidget::taoTabQuaHan() {
    QWidget* vung = new QWidget();
    QVBoxLayout* boCuc = new QVBoxLayout(vung);
    boCuc->setContentsMargins(24, 20, 24, 20);
    boCuc->setSpacing(12);

    QLabel* nhanTieuDe = new QLabel("⚠️  Danh sách sách quá hạn chưa trả");
    nhanTieuDe->setStyleSheet("font-size: 16px; font-weight: bold; color: #B71C1C;");

    bangQuaHan = new QTableWidget();
    bangQuaHan->setColumnCount(5);
    bangQuaHan->setHorizontalHeaderLabels({"Mã sách", "Tên người mượn", "SĐT người mượn", "Hạn trả", "Số ngày quá hạn"});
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
        "Xuất toàn bộ thống kê thư viện ra file PDF chuyên nghiệp,\n"
        "trình bày giống mẫu phiếu mượn/trả sách, bao gồm: danh sách đang mượn,\n"
        "sách quá hạn và các số liệu tổng hợp.",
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

    QPushButton* nutXuat = new QPushButton("📥  Xuất báo cáo ra file PDF", card);
    nutXuat->setCursor(Qt::PointingHandCursor);
    nutXuat->setFixedHeight(46);
    nutXuat->setStyleSheet(styleNut("#1565C0"));

    boCucCard->insertWidget(0, nhanIcon);
    boCucCard->insertWidget(1, nhanTieuDe);
    boCucCard->insertWidget(2, nhanMoTa);
    boCucCard->insertWidget(3, duongKe);
    boCucCard->insertWidget(4, nhanNoidung);

    boCucCard->addSpacing(8);
    boCucCard->addWidget(nutXuat);

    connect(nutXuat, &QPushButton::clicked, this, &ThongKeBaoCaoWidget::xuLyXuatBaoCao);

    boCuc->addWidget(card, 0, Qt::AlignHCenter);
    cuon->setWidget(vung);
    return cuon;
}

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
            bangDangMuon->setItem(hang, 1, new QTableWidgetItem(QString::fromStdString(docGia.getName())));
            bangDangMuon->setItem(hang, 2, new QTableWidgetItem(QString::fromStdString(docGia.getPhone())));
            bangDangMuon->setItem(hang, 3, new QTableWidgetItem(QString::fromStdString(info.borrowDate.toString())));
            bangDangMuon->setItem(hang, 4, new QTableWidgetItem(QString::fromStdString(info.dueDate.toString())));
        }
    }

    if (bangDangMuon->rowCount() == 0) {
        bangDangMuon->insertRow(0);
        QTableWidgetItem* item = new QTableWidgetItem("Hiện không có sách nào đang được mượn.");
        item->setTextAlignment(Qt::AlignCenter);
        bangDangMuon->setItem(0, 0, item);
        bangDangMuon->setSpan(0, 0, 1, 5);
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
            QTableWidgetItem* itemTenNguoi = new QTableWidgetItem(QString::fromStdString(docGia.getName()));
            QTableWidgetItem* itemMaNguoi = new QTableWidgetItem(QString::fromStdString(docGia.getPhone()));
            QTableWidgetItem* itemHanTra = new QTableWidgetItem(QString::fromStdString(info.dueDate.toString()));
            QTableWidgetItem* itemSoNgay = new QTableWidgetItem(QString::number(soNgayQuaHan) + " ngày");

            QColor mauDo(255, 235, 235);
            for (QTableWidgetItem* it : {itemMaSach, itemTenNguoi, itemMaNguoi, itemHanTra, itemSoNgay}) {
                it->setBackground(mauDo);
                it->setForeground(QColor("#B71C1C"));
            }

            bangQuaHan->setItem(hang, 0, itemMaSach);
            bangQuaHan->setItem(hang, 1, itemTenNguoi);
            bangQuaHan->setItem(hang, 2, itemMaNguoi);
            bangQuaHan->setItem(hang, 3, itemHanTra);
            bangQuaHan->setItem(hang, 4, itemSoNgay);
        }
    }

    if (bangQuaHan->rowCount() == 0) {
        bangQuaHan->insertRow(0);
        QTableWidgetItem* item = new QTableWidgetItem("✅  Không có sách nào quá hạn.");
        item->setTextAlignment(Qt::AlignCenter);
        item->setForeground(QColor("#2E7D32"));
        bangQuaHan->setItem(0, 0, item);
        bangQuaHan->setSpan(0, 0, 1, 5);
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

void ThongKeBaoCaoWidget::xuLyXuatBaoCao() {

    QString tenMacDinh = "BaoCao_ThuVien_" +
                         QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss") + ".pdf";

    QString duongDan = QFileDialog::getSaveFileName(
        this,
        "Lưu báo cáo thư viện (PDF)",
        QDir::homePath() + "/" + tenMacDinh,
        "PDF Files (*.pdf)",
        nullptr,
        QFileDialog::DontUseNativeDialog
    );

    if (duongDan.isEmpty())
        return;

    if (!duongDan.endsWith(".pdf", Qt::CaseInsensitive))
        duongDan += ".pdf";

    try {
        QString soBaoCao = QString("BC-%1").arg(QDateTime::currentDateTime().toString("yyyyMMdd-HHmmss"));
        QString ngayLap  = QDate::currentDate().toString("dd/MM/yyyy");
        QString gioLap   = QTime::currentTime().toString("HH:mm");

        // ---- Số liệu tổng hợp ----
        auto stats = quanLy.getStatistics();

        // ---- Bảng sách đang được mượn ----
        QString hangDangMuon;
        int sttDangMuon = 1;
        auto& danhSachDocGia = quanLy.getBorrowers();
        for (const auto& docGia : danhSachDocGia) {
            for (const auto& info : docGia.getBorrowingHistory()) {
                if (info.isReturned()) continue;
                hangDangMuon += QString(
                    "<tr>"
                    "  <td style='border-bottom:1px solid #E2E8F0;padding:7px;text-align:center;'>%1</td>"
                    "  <td style='border-bottom:1px solid #E2E8F0;padding:7px;font-weight:bold;color:#1E3A8A;'>%2</td>"
                    "  <td style='border-bottom:1px solid #E2E8F0;padding:7px;color:#0F172A;'>%3</td>"
                    "  <td style='border-bottom:1px solid #E2E8F0;padding:7px;color:#475569;'>%4</td>"
                    "  <td style='border-bottom:1px solid #E2E8F0;padding:7px;color:#475569;'>%5</td>"
                    "  <td style='border-bottom:1px solid #E2E8F0;padding:7px;color:#B91C1C;font-weight:bold;'>%6</td>"
                    "</tr>"
                ).arg(sttDangMuon++)
                 .arg(QString::fromStdString(info.bookId))
                 .arg(QString::fromStdString(docGia.getName()))
                 .arg(QString::fromStdString(docGia.getPhone()))
                 .arg(QString::fromStdString(info.borrowDate.toString()))
                 .arg(QString::fromStdString(info.dueDate.toString()));
            }
        }
        if (hangDangMuon.isEmpty()) {
            hangDangMuon = "<tr><td colspan='6' style='padding:14px;text-align:center;color:#64748B;font-style:italic;'>"
                           "Hiện không có sách nào đang được mượn.</td></tr>";
        }

        // ---- Bảng sách quá hạn ----
        QString hangQuaHan;
        int sttQuaHan = 1;
        Date homNay = Date::today();
        for (const auto& docGia : danhSachDocGia) {
            for (const auto& info : docGia.getBorrowingHistory()) {
                if (info.isReturned()) continue;
                if (!(homNay > info.dueDate)) continue;

                int soNgayQuaHan = info.dueDate.daysBetween(homNay);
                hangQuaHan += QString(
                    "<tr style='background-color:#FEF2F2;'>"
                    "  <td style='border-bottom:1px solid #FCA5A5;padding:7px;text-align:center;color:#991B1B;'>%1</td>"
                    "  <td style='border-bottom:1px solid #FCA5A5;padding:7px;font-weight:bold;color:#B91C1C;'>%2</td>"
                    "  <td style='border-bottom:1px solid #FCA5A5;padding:7px;color:#991B1B;'>%3</td>"
                    "  <td style='border-bottom:1px solid #FCA5A5;padding:7px;color:#991B1B;'>%4</td>"
                    "  <td style='border-bottom:1px solid #FCA5A5;padding:7px;color:#991B1B;'>%5</td>"
                    "  <td style='border-bottom:1px solid #FCA5A5;padding:7px;text-align:center;font-weight:bold;color:#B91C1C;'>%6 ngày</td>"
                    "</tr>"
                ).arg(sttQuaHan++)
                 .arg(QString::fromStdString(info.bookId))
                 .arg(QString::fromStdString(docGia.getName()))
                 .arg(QString::fromStdString(docGia.getPhone()))
                 .arg(QString::fromStdString(info.dueDate.toString()))
                 .arg(soNgayQuaHan);
            }
        }
        if (hangQuaHan.isEmpty()) {
            hangQuaHan = "<tr><td colspan='6' style='padding:14px;text-align:center;color:#15803D;font-style:italic;'>"
                        "✅ Không có sách nào quá hạn.</td></tr>";
        }

        // ---- Các thẻ số liệu tổng hợp (đồng bộ màu với tab Tổng Quan) ----
        QString theSoLieu = QString(
            "<table style='width:100%;border-collapse:separate;border-spacing:8px;margin-bottom:4px;'>"
            "  <tr>"
            "    <td style='width:33.3%;background-color:#1565C0;border-radius:8px;padding:12px 14px;color:#FFFFFF;'>"
            "      <div style='font-size:11px;color:rgba(255,255,255,0.85);'>📚 Tổng số đầu sách</div>"
            "      <div style='font-size:20px;font-weight:bold;margin-top:2px;'>%1</div></td>"
            "    <td style='width:33.3%;background-color:#2E7D32;border-radius:8px;padding:12px 14px;color:#FFFFFF;'>"
            "      <div style='font-size:11px;color:rgba(255,255,255,0.85);'>✅ Sách còn trong kho</div>"
            "      <div style='font-size:20px;font-weight:bold;margin-top:2px;'>%2</div></td>"
            "    <td style='width:33.3%;background-color:#E65100;border-radius:8px;padding:12px 14px;color:#FFFFFF;'>"
            "      <div style='font-size:11px;color:rgba(255,255,255,0.85);'>📖 Sách đang được mượn</div>"
            "      <div style='font-size:20px;font-weight:bold;margin-top:2px;'>%3</div></td>"
            "  </tr>"
            "  <tr>"
            "    <td style='background-color:#6A1B9A;border-radius:8px;padding:12px 14px;color:#FFFFFF;'>"
            "      <div style='font-size:11px;color:rgba(255,255,255,0.85);'>👥 Người đang mượn sách</div>"
            "      <div style='font-size:20px;font-weight:bold;margin-top:2px;'>%4</div></td>"
            "    <td style='background-color:#00695C;border-radius:8px;padding:12px 14px;color:#FFFFFF;'>"
            "      <div style='font-size:11px;color:rgba(255,255,255,0.85);'>🏆 Người mượn nhiều nhất</div>"
            "      <div style='font-size:16px;font-weight:bold;margin-top:2px;'>%5</div></td>"
            "    <td style='background-color:#B71C1C;border-radius:8px;padding:12px 14px;color:#FFFFFF;'>"
            "      <div style='font-size:11px;color:rgba(255,255,255,0.85);'>💰 Tổng tiền phạt thu</div>"
            "      <div style='font-size:18px;font-weight:bold;margin-top:2px;'>%6 VNĐ</div></td>"
            "  </tr>"
            "</table>"
        ).arg(stats.totalBooks)
         .arg(stats.totalAvailable)
         .arg(stats.totalBorrowed)
         .arg(stats.activeBorrowers)
         .arg(stats.topBorrower.empty() ? "(chưa có)" : QString::fromStdString(stats.topBorrower))
         .arg(QString::number(stats.totalFine, 'f', 0));

        QPrinter printer(QPrinter::HighResolution);
        printer.setOutputFormat(QPrinter::PdfFormat);
        printer.setOutputFileName(duongDan);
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
            "      <div>Số báo cáo: <b style='color:#1E3A8A;'>%1</b></div>"
            "      <div>Ngày lập: <b>%2</b> &nbsp;-&nbsp; Giờ lập: <b>%3</b></div>"
            "    </td>"
            "  </tr>"
            "</table>"

            // Title
            "<div style='text-align:center;margin-bottom:20px;'>"
            "  <div style='font-size:20px;font-weight:bold;color:#1E3A8A;text-transform:uppercase;letter-spacing:1px;'>BÁO CÁO TỔNG HỢP THƯ VIỆN</div>"
            "</div>"

            // Section I - Thống kê
            "<div style='font-size:12px;font-weight:bold;color:#1E3A8A;text-transform:uppercase;border-bottom:1px solid #93C5FD;padding-bottom:4px;margin-bottom:10px;'>I. SỐ LIỆU THỐNG KÊ TỔNG HỢP</div>"
            "%4"

            // Section II - Dang muon
            "<div style='font-size:12px;font-weight:bold;color:#1E3A8A;text-transform:uppercase;border-bottom:1px solid #93C5FD;padding-bottom:4px;margin:16px 0 10px 0;'>II. DANH SÁCH SÁCH ĐANG ĐƯỢC MƯỢN</div>"
            "<table style='width:100%;border-collapse:collapse;margin-bottom:12px;font-size:12px;'>"
            "  <thead>"
            "    <tr style='background-color:#1E3A8A;color:#FFFFFF;'>"
            "      <th style='padding:7px;width:6%;text-align:center;'>STT</th>"
            "      <th style='padding:7px;width:14%;text-align:left;'>Mã Sách</th>"
            "      <th style='padding:7px;width:22%;text-align:left;'>Người Mượn</th>"
            "      <th style='padding:7px;width:16%;text-align:left;'>SĐT</th>"
            "      <th style='padding:7px;width:18%;text-align:left;'>Ngày Mượn</th>"
            "      <th style='padding:7px;width:18%;text-align:left;'>Hạn Trả</th>"
            "    </tr>"
            "  </thead>"
            "  <tbody>%5</tbody>"
            "</table>"

            // Section III - Qua han
            "<div style='font-size:12px;font-weight:bold;color:#B91C1C;text-transform:uppercase;border-bottom:1px solid #FCA5A5;padding-bottom:4px;margin:16px 0 10px 0;'>III. DANH SÁCH SÁCH QUÁ HẠN CHƯA TRẢ</div>"
            "<table style='width:100%;border-collapse:collapse;margin-bottom:16px;font-size:12px;'>"
            "  <thead>"
            "    <tr style='background-color:#B91C1C;color:#FFFFFF;'>"
            "      <th style='padding:7px;width:6%;text-align:center;'>STT</th>"
            "      <th style='padding:7px;width:14%;text-align:left;'>Mã Sách</th>"
            "      <th style='padding:7px;width:22%;text-align:left;'>Người Mượn</th>"
            "      <th style='padding:7px;width:16%;text-align:left;'>SĐT</th>"
            "      <th style='padding:7px;width:16%;text-align:left;'>Hạn Trả</th>"
            "      <th style='padding:7px;width:16%;text-align:center;'>Số Ngày Quá Hạn</th>"
            "    </tr>"
            "  </thead>"
            "  <tbody>%6</tbody>"
            "</table>"

            // Note box
            "<div style='border:1px solid #93C5FD;background-color:#EFF6FF;border-radius:6px;padding:10px 14px;margin-bottom:20px;font-size:12px;color:#1E3A8A;'>"
            "  <b>📌 GHI CHÚ:</b> Báo cáo được hệ thống tự động tổng hợp tại thời điểm lập. "
            "  Mức phí phạt trả trễ hạn áp dụng: <b>30,000 VND / ngày / cuốn</b>."
            "</div>"

            // Signatures
            "<table style='width:100%;font-size:13px;margin-top:24px;'>"
            "  <tr>"
            "    <td style='width:50%;text-align:center;vertical-align:top;'>"
            "      <b>NGƯỜI LẬP BÁO CÁO</b><br/>"
            "      <i style='font-size:11px;color:#64748B;'>(Ký và ghi rõ họ tên)</i><br/><br/><br/><br/>"
            "      <b>Thủ Thư / Quản Trị Viên</b>"
            "    </td>"
            "    <td style='width:50%;text-align:center;vertical-align:top;'>"
            "      <b>XÁC NHẬN CỦA BAN QUẢN LÝ</b><br/>"
            "      <i style='font-size:11px;color:#64748B;'>(Ký và ghi rõ họ tên)</i><br/><br/><br/><br/>"
            "      <b>Giám Đốc Thư Viện</b>"
            "    </td>"
            "  </tr>"
            "</table>"

            "</div></div></body></html>"
        ).arg(soBaoCao, ngayLap, gioLap, theSoLieu, hangDangMuon, hangQuaHan));

        doc.print(&printer);

        QMessageBox::information(
            this,
            "Xuất báo cáo thành công",
            "✅  Báo cáo PDF đã được lưu tại:\n" + duongDan
        );
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, "Lỗi xuất báo cáo",
            QString("Không thể tạo báo cáo PDF:\n%1").arg(ex.what()));
    } catch (...) {
        QMessageBox::critical(this, "Lỗi xuất báo cáo",
            "Không thể tạo báo cáo PDF do lỗi không xác định. Vui lòng kiểm tra đường dẫn lưu file.");
    }
}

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
