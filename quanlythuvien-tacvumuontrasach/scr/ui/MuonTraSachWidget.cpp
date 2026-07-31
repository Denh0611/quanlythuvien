#include "ui/MuonTraSachWidget.h"
#include "services/BorrowReturnService.h"
#include <QMessageBox>
#include <QDateTime>
#include <QSplitter>
#include <QFont>
#include <QScrollBar>

QString MuonTraSachWidget::styleNut(const QString& mauChinh) {
    return QString(
        "QPushButton {"
        "  background: %1;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 8px;"
        "  padding: 10px 24px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover { background: %1; opacity: 0.85; }"
        "QPushButton:pressed { padding: 11px 23px 9px 25px; }"
        "QPushButton:disabled { background: #b0bec5; color: #eceff1; }"
    ).arg(mauChinh);
}

QString MuonTraSachWidget::styleONhap() {
    return
        "QLineEdit {"
        "  border: 1.5px solid #e0e0e0;"
        "  border-radius: 6px;"
        "  padding: 8px 12px;"
        "  font-size: 13px;"
        "  background: #fafafa;"
        "}"
        "QLineEdit:focus {"
        "  border: 1.5px solid #42a5f5;"
        "  background: white;"
        "}"
        "QLineEdit[readOnly='true'] {"
        "  background: #f5f5f5;"
        "  color: #757575;"
        "}";
}

QString MuonTraSachWidget::styleScroll() {
    return
        "QScrollArea { background: transparent; border: none; }"
        "QScrollArea > QWidget > QWidget { background: transparent; }"
        "QScrollBar:vertical {"
        "  background: transparent;"
        "  width: 8px;"
        "  margin: 2px 0 2px 0;"
        "}"
        "QScrollBar::handle:vertical {"
        "  background: #c5cae9;"
        "  border-radius: 4px;"
        "  min-height: 24px;"
        "}"
        "QScrollBar::handle:vertical:hover { background: #9fa8da; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }"
        "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: none; }";
}

QString MuonTraSachWidget::styleDateEdit() {
    return
        "QDateEdit {"
        "  border: 1.5px solid #e0e0e0;"
        "  border-radius: 6px;"
        "  padding: 7px 10px;"
        "  font-size: 12px;"
        "  background: #fafafa;"
        "  color: #1a237e;"
        "}"
        "QDateEdit:focus {"
        "  border: 1.5px solid #42a5f5;"
        "  background: white;"
        "}"
        "QDateEdit::drop-down {"
        "  border: none;"
        "  width: 20px;"
        "}"
        "QDateEdit QAbstractItemView {"
        "  selection-background-color: #42a5f5;"
        "}";
}

QString MuonTraSachWidget::styleTable() {
    return
        "QTableWidget {"
        "  border: 1px solid #e8eaf6;"
        "  border-radius: 8px;"
        "  background: white;"
        "  gridline-color: #f3f4f6;"
        "  font-size: 13px;"
        "}"
        "QTableWidget::item { padding: 8px; }"
        "QTableWidget::item:selected {"
        "  background: #e3f2fd;"
        "  color: #1565c0;"
        "}"
        "QHeaderView::section {"
        "  background: #1565c0;"
        "  color: white;"
        "  padding: 10px 8px;"
        "  font-weight: bold;"
        "  font-size: 13px;"
        "  border: none;"
        "}";
}

MuonTraSachWidget::MuonTraSachWidget(LibraryManager& manager, QWidget* cha)
    : QWidget(cha), quanLy(manager)
{
    thietLapGiaoDien();
    lamMoiBangSachMuon();
    lamMoiBangSachTra();
}

// ============================================================
// thietLapGiaoDien - layout tong the
// ============================================================
void MuonTraSachWidget::thietLapGiaoDien() {
    setStyleSheet("background: #f8faff;");

    QVBoxLayout* boCuc = new QVBoxLayout(this);
    boCuc->setContentsMargins(24, 24, 24, 24);
    boCuc->setSpacing(0);

    // Tiêu đề trang: nội dung được cập nhật động theo chức năng được chọn
    // từ thanh điều hướng bên ngoài (không còn nút chuyển tab nội bộ).
    nhanTieuTrang = new QLabel("📥  Mượn Sách");
    nhanTieuTrang->setStyleSheet(
        "font-size: 22px; font-weight: bold; color: #1a237e;"
        "padding-bottom: 4px;"
    );
    boCuc->addWidget(nhanTieuTrang);

    nhanMoTaTrang = new QLabel("Quản lý lượt mượn sách của độc giả");
    nhanMoTaTrang->setStyleSheet("font-size: 13px; color: #78909c; margin-bottom: 16px;");
    boCuc->addWidget(nhanMoTaTrang);

    vungNoi = new QStackedWidget();
    vungNoi->setStyleSheet("background: transparent;");
    vungNoi->addWidget(taoTabMuon());
    vungNoi->addWidget(taoTabTra());
    boCuc->addWidget(vungNoi, 1);
}

// ============================================================
// boLayoutForm - boc noi dung form ben trong mot QScrollArea de
// khi form co nhieu truong (vi du them cac o chon ngay), nguoi
// dung van co the keo len/xuong xem het cac truong da nhap ma
// khong bi mat/che chu.
// ============================================================
QWidget* MuonTraSachWidget::boLayoutForm(QWidget* khungForm) {
    QVBoxLayout* boCucKhung = new QVBoxLayout(khungForm);
    boCucKhung->setContentsMargins(0, 0, 0, 0);
    boCucKhung->setSpacing(0);

    QScrollArea* cuonForm = new QScrollArea();
    cuonForm->setWidgetResizable(true);
    cuonForm->setFrameShape(QFrame::NoFrame);
    cuonForm->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    cuonForm->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    cuonForm->setStyleSheet(styleScroll());
    boCucKhung->addWidget(cuonForm);

    QWidget* noiDungForm = new QWidget();
    noiDungForm->setStyleSheet("background: transparent;");
    cuonForm->setWidget(noiDungForm);

    return noiDungForm;
}

QWidget* MuonTraSachWidget::taoTabMuon() {
    QWidget* trang = new QWidget();
    trang->setStyleSheet("background: transparent;");
    QHBoxLayout* boCucNgang = new QHBoxLayout(trang);
    boCucNgang->setContentsMargins(0, 16, 0, 0);
    boCucNgang->setSpacing(16);

    QWidget* khungBang = new QWidget();
    khungBang->setStyleSheet("background: white; border-radius: 12px;");
    QVBoxLayout* lt = new QVBoxLayout(khungBang);
    lt->setContentsMargins(16, 16, 16, 16);
    lt->setSpacing(10);

    QLabel* tieu = new QLabel("Danh sách sách có thể mượn");
    tieu->setStyleSheet("font-size: 14px; font-weight: bold; color: #37474f;");
    lt->addWidget(tieu);

    oTimSachMuon = new QLineEdit();
    oTimSachMuon->setPlaceholderText("Tìm kiếm theo tên, tác giả, thể loại...");
    oTimSachMuon->setStyleSheet(styleONhap());
    lt->addWidget(oTimSachMuon);

    bangSachMuon = new QTableWidget();
    bangSachMuon->setColumnCount(5);
    bangSachMuon->setHorizontalHeaderLabels({"Mã sách", "Tên sách", "Tác giả", "Thể loại", "Còn lại"});
    bangSachMuon->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    bangSachMuon->setSelectionBehavior(QAbstractItemView::SelectRows);
    bangSachMuon->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bangSachMuon->setAlternatingRowColors(true);
    bangSachMuon->verticalHeader()->setVisible(false);
    bangSachMuon->setStyleSheet(styleTable());
    bangSachMuon->setMinimumHeight(280);
    bangSachMuon->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    bangSachMuon->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    bangSachMuon->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    bangSachMuon->verticalScrollBar()->setSingleStep(20);
    lt->addWidget(bangSachMuon, 1);

    boCucNgang->addWidget(khungBang, 3);

    QWidget* khungForm = new QWidget();
    khungForm->setStyleSheet("background: white; border-radius: 12px;");
    khungForm->setMinimumWidth(340);
    khungForm->setMaximumWidth(360);
    QWidget* noiDungFormMuon = boLayoutForm(khungForm);
    QVBoxLayout* ltForm = new QVBoxLayout(noiDungFormMuon);
    ltForm->setContentsMargins(20, 20, 20, 20);
    ltForm->setSpacing(12);

    QLabel* tieuForm = new QLabel("Thông tin mượn sách");
    tieuForm->setStyleSheet("font-size: 14px; font-weight: bold; color: #37474f;");
    ltForm->addWidget(tieuForm);

    QFrame* duong = new QFrame(); duong->setFrameShape(QFrame::HLine);
    duong->setStyleSheet("color: #e0e0e0;"); ltForm->addWidget(duong);

    auto taoNhan = [](const QString& txt) {
        QLabel* l = new QLabel(txt);
        l->setStyleSheet("font-size: 12px; color: #78909c; font-weight: bold;");
        return l;
    };

    ltForm->addWidget(taoNhan("MÃ SÁCH"));
    oMaSachMuon = new QLineEdit(); oMaSachMuon->setPlaceholderText("Chọn từ bảng hoặc nhập...");
    oMaSachMuon->setStyleSheet(styleONhap()); ltForm->addWidget(oMaSachMuon);

    ltForm->addWidget(taoNhan("TÊN SÁCH"));
    oTenSachMuon = new QLineEdit(); oTenSachMuon->setReadOnly(true);
    oTenSachMuon->setPlaceholderText("Tự động điền khi chọn sách");
    oTenSachMuon->setStyleSheet(styleONhap()); ltForm->addWidget(oTenSachMuon);

    ltForm->addWidget(taoNhan("MÃ ĐỘC GIẢ"));
    oMaNguoiMuon = new QLineEdit(); oMaNguoiMuon->setPlaceholderText("Nhập mã độc giả...");
    oMaNguoiMuon->setStyleSheet(styleONhap()); ltForm->addWidget(oMaNguoiMuon);

    ltForm->addWidget(taoNhan("TÊN ĐỘC GIẢ"));
    oTenNguoiMuon = new QLineEdit(); oTenNguoiMuon->setReadOnly(true);
    oTenNguoiMuon->setPlaceholderText("Tự động điền khi nhập mã");
    oTenNguoiMuon->setStyleSheet(styleONhap()); ltForm->addWidget(oTenNguoiMuon);

    ltForm->addWidget(taoNhan("NGÀY MƯỢN"));
    oNgayMuon = new QDateEdit(QDate::currentDate());
    oNgayMuon->setCalendarPopup(true);
    oNgayMuon->setDisplayFormat("dd/MM/yyyy");
    oNgayMuon->setStyleSheet(styleDateEdit());
    ltForm->addWidget(oNgayMuon);

    ltForm->addWidget(taoNhan("HẠN TRẢ"));
    oHanTraMuon = new QDateEdit(QDate::currentDate().addDays(7));
    oHanTraMuon->setCalendarPopup(true);
    oHanTraMuon->setDisplayFormat("dd/MM/yyyy");
    oHanTraMuon->setStyleSheet(styleDateEdit());
    ltForm->addWidget(oHanTraMuon);

    ltForm->addStretch();

    nhanThongBaoMuon = new QLabel(); nhanThongBaoMuon->setWordWrap(true);
    nhanThongBaoMuon->setStyleSheet("font-size: 12px;"); ltForm->addWidget(nhanThongBaoMuon);

    nutMuon = new QPushButton("Xác nhận mượn sách");
    nutMuon->setStyleSheet(styleNut("#1565c0"));
    nutMuon->setCursor(Qt::PointingHandCursor);
    nutMuon->setFixedHeight(42);
    ltForm->addWidget(nutMuon);

    boCucNgang->addWidget(khungForm);

    connect(oTimSachMuon, &QLineEdit::textChanged, this, &MuonTraSachWidget::timKiemSachMuon);
    connect(bangSachMuon, &QTableWidget::cellClicked, this, &MuonTraSachWidget::chonSachTuBangMuon);
    connect(nutMuon, &QPushButton::clicked, this, &MuonTraSachWidget::xuLyMuonSach);
    connect(oNgayMuon, &QDateEdit::dateChanged, this, &MuonTraSachWidget::ngayMuonThayDoi);

    connect(oMaNguoiMuon, &QLineEdit::textChanged, [this](const QString& ma) {
        oTenNguoiMuon->clear();
        for (auto& br : quanLy.getBorrowers()) {
            if (QString::fromStdString(br.getId()) == ma.trimmed()) {
                oTenNguoiMuon->setText(QString::fromStdString(br.getName()));
                break;
            }
        }
    });

    connect(oMaSachMuon, &QLineEdit::textChanged, [this](const QString& ma) {
        oTenSachMuon->clear();
        for (auto& bk : quanLy.getBooks()) {
            if (QString::fromStdString(bk.getId()) == ma.trimmed()) {
                oTenSachMuon->setText(QString::fromStdString(bk.getTitle()));
                break;
            }
        }
    });

    return trang;
}

QWidget* MuonTraSachWidget::taoTabTra() {
    QWidget* trang = new QWidget();
    trang->setStyleSheet("background: transparent;");
    QHBoxLayout* boCucNgang = new QHBoxLayout(trang);
    boCucNgang->setContentsMargins(0, 16, 0, 0);
    boCucNgang->setSpacing(16);

    QWidget* khungBang = new QWidget();
    khungBang->setStyleSheet("background: white; border-radius: 12px;");
    QVBoxLayout* lt = new QVBoxLayout(khungBang);
    lt->setContentsMargins(16, 16, 16, 16);
    lt->setSpacing(10);

    QLabel* tieu = new QLabel("Danh sách phiếu mượn chưa trả");
    tieu->setStyleSheet("font-size: 14px; font-weight: bold; color: #37474f;");
    lt->addWidget(tieu);

    oTimSachTra = new QLineEdit();
    oTimSachTra->setPlaceholderText("Tìm theo mã sách, tên sách, mã độc giả...");
    oTimSachTra->setStyleSheet(styleONhap());
    lt->addWidget(oTimSachTra);

    bangSachTra = new QTableWidget();
    bangSachTra->setColumnCount(6);
    bangSachTra->setHorizontalHeaderLabels(
        {"Mã sách", "Tên sách", "Mã độc giả", "Tên độc giả", "Ngày mượn", "Hạn trả"});
    bangSachTra->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    bangSachTra->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    bangSachTra->setSelectionBehavior(QAbstractItemView::SelectRows);
    bangSachTra->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bangSachTra->setAlternatingRowColors(true);
    bangSachTra->verticalHeader()->setVisible(false);
    bangSachTra->setStyleSheet(styleTable());
    bangSachTra->setMinimumHeight(280);
    bangSachTra->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    bangSachTra->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    bangSachTra->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    bangSachTra->verticalScrollBar()->setSingleStep(20);
    lt->addWidget(bangSachTra, 1);

    boCucNgang->addWidget(khungBang, 3);

    QWidget* khungForm = new QWidget();
    khungForm->setStyleSheet("background: white; border-radius: 12px;");
    khungForm->setMinimumWidth(340);
    khungForm->setMaximumWidth(360);
    QWidget* noiDungFormTra = boLayoutForm(khungForm);
    QVBoxLayout* ltForm = new QVBoxLayout(noiDungFormTra);
    ltForm->setContentsMargins(20, 20, 20, 20);
    ltForm->setSpacing(12);

    QLabel* tieuForm = new QLabel("Thông tin trả sách");
    tieuForm->setStyleSheet("font-size: 14px; font-weight: bold; color: #37474f;");
    ltForm->addWidget(tieuForm);

    QFrame* duong = new QFrame(); duong->setFrameShape(QFrame::HLine);
    duong->setStyleSheet("color: #e0e0e0;"); ltForm->addWidget(duong);

    auto taoNhan = [](const QString& txt) {
        QLabel* l = new QLabel(txt);
        l->setStyleSheet("font-size: 12px; color: #78909c; font-weight: bold;");
        return l;
    };

    ltForm->addWidget(taoNhan("MÃ SÁCH"));
    oMaPhieuTra = new QLineEdit(); oMaPhieuTra->setPlaceholderText("Chọn từ bảng hoặc nhập...");
    oMaPhieuTra->setStyleSheet(styleONhap()); ltForm->addWidget(oMaPhieuTra);

    ltForm->addWidget(taoNhan("TÊN SÁCH"));
    oTenSachTra = new QLineEdit(); oTenSachTra->setReadOnly(true);
    oTenSachTra->setPlaceholderText("Tự động điền khi chọn");
    oTenSachTra->setStyleSheet(styleONhap()); ltForm->addWidget(oTenSachTra);

    ltForm->addWidget(taoNhan("MÃ ĐỘC GIẢ"));
    oMaNguoiTra = new QLineEdit(); oMaNguoiTra->setPlaceholderText("Nhập mã độc giả...");
    oMaNguoiTra->setStyleSheet(styleONhap()); ltForm->addWidget(oMaNguoiTra);

    ltForm->addWidget(taoNhan("TÊN ĐỘC GIẢ"));
    oTenNguoiTra = new QLineEdit(); oTenNguoiTra->setReadOnly(true);
    oTenNguoiTra->setStyleSheet(styleONhap()); ltForm->addWidget(oTenNguoiTra);

    ltForm->addWidget(taoNhan("HẠN TRẢ"));
    oHanTra = new QLineEdit(); oHanTra->setReadOnly(true);
    oHanTra->setStyleSheet(styleONhap()); ltForm->addWidget(oHanTra);

    ltForm->addWidget(taoNhan("NGÀY TRẢ THỰC TẾ"));
    oNgayTraThucTe = new QDateEdit(QDate::currentDate());
    oNgayTraThucTe->setCalendarPopup(true);
    oNgayTraThucTe->setDisplayFormat("dd/MM/yyyy");
    oNgayTraThucTe->setStyleSheet(styleDateEdit());
    ltForm->addWidget(oNgayTraThucTe);

    ltForm->addWidget(taoNhan("TIỀN PHẠT DỰ KIẾN"));
    nhanTienPhat = new QLabel("—");
    nhanTienPhat->setWordWrap(true);
    nhanTienPhat->setMinimumHeight(36);
    nhanTienPhat->setStyleSheet(
        "font-size: 14px; font-weight: bold; color: #c62828;"
        "background: #fff3e0; border-radius: 6px; padding: 8px 12px;"
    );
    ltForm->addWidget(nhanTienPhat);

    ltForm->addStretch();

    nhanThongBaoTra = new QLabel(); nhanThongBaoTra->setWordWrap(true);
    nhanThongBaoTra->setStyleSheet("font-size: 12px;"); ltForm->addWidget(nhanThongBaoTra);

    nutTra = new QPushButton("Xác nhận trả sách");
    nutTra->setStyleSheet(styleNut("#2e7d32"));
    nutTra->setCursor(Qt::PointingHandCursor);
    nutTra->setFixedHeight(42);
    ltForm->addWidget(nutTra);

    boCucNgang->addWidget(khungForm);

    connect(oTimSachTra, &QLineEdit::textChanged, this, &MuonTraSachWidget::timKiemSachTra);
    connect(bangSachTra, &QTableWidget::cellClicked, this, &MuonTraSachWidget::chonSachTuBangTra);
    connect(nutTra, &QPushButton::clicked, this, &MuonTraSachWidget::xuLyTraSach);
    connect(oNgayTraThucTe, &QDateEdit::dateChanged, this, &MuonTraSachWidget::ngayTraThucTeThayDoi);

    connect(oMaNguoiTra, &QLineEdit::textChanged, [this](const QString& ma) {
        oTenNguoiTra->clear(); oHanTra->clear(); nhanTienPhat->setText("—");
        for (auto& br : quanLy.getBorrowers()) {
            if (QString::fromStdString(br.getId()) == ma.trimmed()) {
                oTenNguoiTra->setText(QString::fromStdString(br.getName()));
                QString maSach = oMaPhieuTra->text().trimmed();
                if (!maSach.isEmpty()) {
                    BorrowInfo* info = nullptr;
                    for (auto& bi : br.getBorrowingHistoryRef()) {
                        if (!bi.isReturned() && bi.bookId == maSach.toStdString()) {
                            info = &bi;
                            break;
                        }
                    }
                    if (info) {
                        oHanTra->setText(QString::fromStdString(info->dueDate.toString()));
                        oNgayTraThucTe->blockSignals(true);
                        oNgayTraThucTe->setDate(QDate::currentDate());
                        oNgayTraThucTe->blockSignals(false);
                        capNhatTienPhatDuKien();
                    }
                }
                break;
            }
        }
    });

    return trang;
}

void MuonTraSachWidget::chuyenTabMuon() {
    vungNoi->setCurrentIndex(0);
    nhanTieuTrang->setText("📥  Mượn Sách");
    nhanMoTaTrang->setText("Quản lý lượt mượn sách của độc giả");
    lamMoiBangSachMuon();
}

void MuonTraSachWidget::chuyenTabTra() {
    vungNoi->setCurrentIndex(1);
    nhanTieuTrang->setText("📤  Trả Sách");
    nhanMoTaTrang->setText("Quản lý lượt trả sách của độc giả");
    lamMoiBangSachTra();
}

void MuonTraSachWidget::lamMoiBangSachMuon(const QString& tuKhoa) {
    bangSachMuon->setRowCount(0);
    auto sach = tuKhoa.isEmpty()
        ? quanLy.getBooks()
        : quanLy.searchBooks(tuKhoa.toStdString());

    for (auto& bk : sach) {
        if (!bk.isAvailable()) continue;
        int hang = bangSachMuon->rowCount();
        bangSachMuon->insertRow(hang);
        bangSachMuon->setItem(hang, 0, new QTableWidgetItem(QString::fromStdString(bk.getId())));
        bangSachMuon->setItem(hang, 1, new QTableWidgetItem(QString::fromStdString(bk.getTitle())));
        bangSachMuon->setItem(hang, 2, new QTableWidgetItem(QString::fromStdString(bk.getAuthor())));
        bangSachMuon->setItem(hang, 3, new QTableWidgetItem(QString::fromStdString(bk.getCategory())));
        auto* itemSoLuong = new QTableWidgetItem(
            QString("%1/%2").arg(bk.getAvailable()).arg(bk.getQuantity()));
        itemSoLuong->setTextAlignment(Qt::AlignCenter);
        bangSachMuon->setItem(hang, 4, itemSoLuong);
    }
    bangSachMuon->resizeColumnsToContents();
    bangSachMuon->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
}

void MuonTraSachWidget::lamMoiBangSachTra(const QString& tuKhoa) {
    bangSachTra->setRowCount(0);
    for (auto& br : quanLy.getBorrowers()) {
        for (auto& info : br.getBorrowingHistory()) {
            if (info.isReturned()) continue;
            QString tenSach;
            for (auto& bk : quanLy.getBooks()) {
                if (bk.getId() == info.bookId) {
                    tenSach = QString::fromStdString(bk.getTitle()); break;
                }
            }
            if (!tuKhoa.isEmpty()) {
                bool khop = QString::fromStdString(info.bookId).contains(tuKhoa, Qt::CaseInsensitive)
                         || tenSach.contains(tuKhoa, Qt::CaseInsensitive)
                         || QString::fromStdString(br.getId()).contains(tuKhoa, Qt::CaseInsensitive)
                         || QString::fromStdString(br.getName()).contains(tuKhoa, Qt::CaseInsensitive);
                if (!khop) continue;
            }
            int hang = bangSachTra->rowCount();
            bangSachTra->insertRow(hang);
            bangSachTra->setItem(hang, 0, new QTableWidgetItem(QString::fromStdString(info.bookId)));
            bangSachTra->setItem(hang, 1, new QTableWidgetItem(tenSach));
            bangSachTra->setItem(hang, 2, new QTableWidgetItem(QString::fromStdString(br.getId())));
            bangSachTra->setItem(hang, 3, new QTableWidgetItem(QString::fromStdString(br.getName())));
            bangSachTra->setItem(hang, 4, new QTableWidgetItem(QString::fromStdString(info.borrowDate.toString())));

            Date hom_nay = Date::today();
            bool quaHan = info.dueDate.daysBetween(hom_nay) > 0;
            auto* itemHan = new QTableWidgetItem(QString::fromStdString(info.dueDate.toString()));
            itemHan->setForeground(quaHan ? QColor("#c62828") : QColor("#2e7d32"));
            itemHan->setFont([&]{ QFont f; f.setBold(quaHan); return f; }());
            bangSachTra->setItem(hang, 5, itemHan);
        }
    }
    bangSachTra->resizeColumnsToContents();
    bangSachTra->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    bangSachTra->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
}

void MuonTraSachWidget::chonSachTuBangMuon(int hang, int) {
    oMaSachMuon->setText(bangSachMuon->item(hang, 0)->text());
    oTenSachMuon->setText(bangSachMuon->item(hang, 1)->text());
    xoaThongBao(nhanThongBaoMuon);
}

void MuonTraSachWidget::chonSachTuBangTra(int hang, int) {
    oMaPhieuTra->setText(bangSachTra->item(hang, 0)->text());
    oTenSachTra->setText(bangSachTra->item(hang, 1)->text());
    oMaNguoiTra->setText(bangSachTra->item(hang, 2)->text());
    oTenNguoiTra->setText(bangSachTra->item(hang, 3)->text());
    oHanTra->setText(bangSachTra->item(hang, 5)->text());
    oNgayTraThucTe->blockSignals(true);
    oNgayTraThucTe->setDate(QDate::currentDate());
    oNgayTraThucTe->blockSignals(false);
    emit oMaNguoiTra->textChanged(oMaNguoiTra->text());
    capNhatTienPhatDuKien();
    xoaThongBao(nhanThongBaoTra);
}

void MuonTraSachWidget::timKiemSachMuon(const QString& tuKhoa) {
    lamMoiBangSachMuon(tuKhoa);
}
void MuonTraSachWidget::timKiemSachTra(const QString& tuKhoa) {
    lamMoiBangSachTra(tuKhoa);
}

void MuonTraSachWidget::xuLyMuonSach() {
    QString maSach    = oMaSachMuon->text().trimmed();
    QString maNguoiMuon = oMaNguoiMuon->text().trimmed();

    if (maSach.isEmpty() || maNguoiMuon.isEmpty()) {
        hienThiThongBao(nhanThongBaoMuon, "⚠  Vui lòng nhập đầy đủ mã sách và mã độc giả.", true);
        return;
    }

    QDate ngayMuonQ = oNgayMuon->date();
    QDate hanTraQ   = oHanTraMuon->date();
    if (hanTraQ <= ngayMuonQ) {
        hienThiThongBao(nhanThongBaoMuon, "⚠  Hạn trả phải sau ngày mượn.", true);
        return;
    }

    Date ngayMuon(ngayMuonQ.day(), ngayMuonQ.month(), ngayMuonQ.year());
    Date hanTra(hanTraQ.day(), hanTraQ.month(), hanTraQ.year());

    BorrowReturnService svc(quanLy);
    string msg;
    bool ok = svc.borrowBook(maSach.toStdString(), maNguoiMuon.toStdString(), ngayMuon, hanTra, msg);

    hienThiThongBao(nhanThongBaoMuon, QString::fromStdString(msg), !ok);

    if (ok) {
        lamSachFormMuon();
        lamMoiBangSachMuon(oTimSachMuon->text());
    }
}

void MuonTraSachWidget::xuLyTraSach() {
    QString maSach    = oMaPhieuTra->text().trimmed();
    QString maNguoiTra = oMaNguoiTra->text().trimmed();

    if (maSach.isEmpty() || maNguoiTra.isEmpty()) {
        hienThiThongBao(nhanThongBaoTra, "⚠  Vui lòng nhập đầy đủ mã sách và mã độc giả.", true);
        return;
    }

    QDate ngayTraQ = oNgayTraThucTe->date();
    Date ngayTra(ngayTraQ.day(), ngayTraQ.month(), ngayTraQ.year());

    BorrowReturnService svc(quanLy);
    double phat = 0;
    string msg;
    bool ok = svc.returnBook(maSach.toStdString(), maNguoiTra.toStdString(), ngayTra, phat, msg);

    hienThiThongBao(nhanThongBaoTra, QString::fromStdString(msg), !ok);

    if (ok) {
        lamSachFormTra();
        lamMoiBangSachTra(oTimSachTra->text());
    }
}

void MuonTraSachWidget::hienThiThongBao(QLabel* nhan, const QString& msg, bool loi) {
    nhan->setText(msg);
    nhan->setStyleSheet(loi
        ? "font-size: 12px; color: #c62828; background: #ffebee;"
          "border-radius: 6px; padding: 8px;"
        : "font-size: 12px; color: #2e7d32; background: #e8f5e9;"
          "border-radius: 6px; padding: 8px;");
}

void MuonTraSachWidget::xoaThongBao(QLabel* nhan) {
    nhan->clear(); nhan->setStyleSheet("");
}

void MuonTraSachWidget::lamSachFormMuon() {
    oMaSachMuon->clear(); oTenSachMuon->clear();
    oMaNguoiMuon->clear(); oTenNguoiMuon->clear();
    oNgayMuon->blockSignals(true);
    oNgayMuon->setDate(QDate::currentDate());
    oNgayMuon->blockSignals(false);
    oHanTraMuon->setDate(QDate::currentDate().addDays(7));
}

void MuonTraSachWidget::lamSachFormTra() {
    oMaPhieuTra->clear(); oTenSachTra->clear();
    oMaNguoiTra->clear(); oTenNguoiTra->clear();
    oHanTra->clear(); nhanTienPhat->setText("—");
    oNgayTraThucTe->blockSignals(true);
    oNgayTraThucTe->setDate(QDate::currentDate());
    oNgayTraThucTe->blockSignals(false);
    nhanTienPhat->setStyleSheet(
        "font-size: 14px; font-weight: bold; color: #c62828;"
        "background: #fff3e0; border-radius: 6px; padding: 8px 12px;");
}

QString MuonTraSachWidget::layNgayHomNay() {
    return QDate::currentDate().toString("dd/MM/yyyy");
}

// ============================================================
// ngayMuonThayDoi - khi thu thu doi ngay muon, tu dong goi y han
// tra la ngay muon + 7 (thu thu van co the chinh lai han tra sau do).
// ============================================================
void MuonTraSachWidget::ngayMuonThayDoi(const QDate& ngay) {
    oHanTraMuon->setDate(ngay.addDays(7));
}

// ============================================================
// ngayTraThucTeThayDoi - khi thu thu chinh ngay tra thuc te,
// cap nhat lai tien phat du kien tuong ung ngay.
// ============================================================
void MuonTraSachWidget::ngayTraThucTeThayDoi(const QDate&) {
    capNhatTienPhatDuKien();
}

// ============================================================
// capNhatTienPhatDuKien - tinh lai tien phat du kien dua tren
// han tra (oHanTra) va ngay tra thuc te (oNgayTraThucTe) hien tai.
// ============================================================
void MuonTraSachWidget::capNhatTienPhatDuKien() {
    QDate han = QDate::fromString(oHanTra->text(), "dd/MM/yyyy");
    if (!han.isValid()) {
        nhanTienPhat->setText("—");
        nhanTienPhat->setStyleSheet(
            "font-size: 14px; font-weight: bold; color: #c62828;"
            "background: #fff3e0; border-radius: 6px; padding: 8px 12px;");
        return;
    }

    QDate ngayTra = oNgayTraThucTe->date();
    int tre = han.daysTo(ngayTra);
    if (tre > 0) {
        nhanTienPhat->setText(
            QString("  %1 ngày × 5.000đ = %2 đ")
            .arg(tre)
            .arg(QLocale().toString((qlonglong)(tre * 5000))));
        nhanTienPhat->setStyleSheet(
            "font-size: 13px; font-weight: bold; color: #c62828;"
            "background: #ffebee; border-radius: 6px; padding: 8px 12px;");
    } else {
        nhanTienPhat->setText("  Không có phạt ✓");
        nhanTienPhat->setStyleSheet(
            "font-size: 13px; font-weight: bold; color: #2e7d32;"
            "background: #e8f5e9; border-radius: 6px; padding: 8px 12px;");
    }
}
