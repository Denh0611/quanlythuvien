#include "ui/ThongBaoQuaHanWidget.h"
#include <QGraphicsDropShadowEffect>
#include <QPoint>
#include <QApplication>
#include <QScreen>

// ============================================================================
// POPUP THÔNG BÁO QUÁ HẠN (MODERN FLOATING CARD)
// ============================================================================

PopupThongBao::PopupThongBao(LibraryManager& manager, QWidget* parent)
    : QDialog(parent, Qt::Popup | Qt::FramelessWindowHint), quanLy(manager)
{
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(450, 480);

    QVBoxLayout* boCucGoc = new QVBoxLayout(this);
    boCucGoc->setContentsMargins(10, 10, 10, 10);

    QFrame* khungChinh = new QFrame(this);
    khungChinh->setStyleSheet(
        "QFrame {"
        "  background-color: #FFFFFF;"
        "  border-radius: 16px;"
        "  border: 1px solid #E2E8F0;"
        "}"
    );

    QGraphicsDropShadowEffect* bongDo = new QGraphicsDropShadowEffect(this);
    bongDo->setBlurRadius(24);
    bongDo->setOffset(0, 8);
    bongDo->setColor(QColor(15, 23, 42, 60));
    khungChinh->setGraphicsEffect(bongDo);

    QVBoxLayout* boCucKhung = new QVBoxLayout(khungChinh);
    boCucKhung->setContentsMargins(0, 0, 0, 0);
    boCucKhung->setSpacing(0);

    // --- HEADER GRADIENT ---
    QWidget* thanhTieuDe = new QWidget(khungChinh);
    thanhTieuDe->setFixedHeight(75);
    thanhTieuDe->setStyleSheet(
        "QWidget {"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #0F172A, stop:1 #1E3A8A);"
        "  border-top-left-radius: 15px;"
        "  border-top-right-radius: 15px;"
        "  border-bottom-left-radius: 0px;"
        "  border-bottom-right-radius: 0px;"
        "}"
    );

    QHBoxLayout* boCucTieuDe = new QHBoxLayout(thanhTieuDe);
    boCucTieuDe->setContentsMargins(20, 12, 20, 12);

    QVBoxLayout* boCucChuTieuDe = new QVBoxLayout();
    boCucChuTieuDe->setSpacing(2);

    QLabel* nhanTieuDeChinh = new QLabel("🔔  Thông Báo Quá Hạn", thanhTieuDe);
    nhanTieuDeChinh->setStyleSheet("color: #FFFFFF; font-size: 16px; font-weight: bold; background: transparent; border: none;");

    nhanTieuDePhu = new QLabel("Hôm nay có 0 trường hợp cần xử lý", thanhTieuDe);
    nhanTieuDePhu->setStyleSheet("color: #94A3B8; font-size: 12px; background: transparent; border: none;");

    boCucChuTieuDe->addWidget(nhanTieuDeChinh);
    boCucChuTieuDe->addWidget(nhanTieuDePhu);

    QPushButton* nutDong = new QPushButton("✕", thanhTieuDe);
    nutDong->setCursor(Qt::PointingHandCursor);
    nutDong->setFixedSize(28, 28);
    nutDong->setStyleSheet(
        "QPushButton {"
        "  background-color: rgba(255, 255, 255, 0.15);"
        "  color: #FFFFFF;"
        "  border: none;"
        "  border-radius: 14px;"
        "  font-size: 13px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: rgba(239, 68, 68, 0.8); }"
    );
    connect(nutDong, &QPushButton::clicked, this, &QDialog::close);

    boCucTieuDe->addLayout(boCucChuTieuDe);
    boCucTieuDe->addStretch();
    boCucTieuDe->addWidget(nutDong);

    // --- BODY SCROLL AREA ---
    QScrollArea* cuonDanhSach = new QScrollArea(khungChinh);
    cuonDanhSach->setWidgetResizable(true);
    cuonDanhSach->setFrameShape(QFrame::NoFrame);
    cuonDanhSach->setStyleSheet("QScrollArea { background: #F8FAFC; border: none; }");

    QWidget* vungNoiDung = new QWidget();
    vungNoiDung->setStyleSheet("background: #F8FAFC; border: none;");
    boCucDanhSach = new QVBoxLayout(vungNoiDung);
    boCucDanhSach->setContentsMargins(14, 14, 14, 14);
    boCucDanhSach->setSpacing(10);
    boCucDanhSach->setAlignment(Qt::AlignTop);

    cuonDanhSach->setWidget(vungNoiDung);

    // --- FOOTER BUTTON ---
    QWidget* thanhChan = new QWidget(khungChinh);
    thanhChan->setFixedHeight(60);
    thanhChan->setStyleSheet(
        "QWidget {"
        "  background-color: #FFFFFF;"
        "  border-top: 1px solid #E2E8F0;"
        "  border-bottom-left-radius: 15px;"
        "  border-bottom-right-radius: 15px;"
        "}"
    );

    QHBoxLayout* boCucChan = new QHBoxLayout(thanhChan);
    boCucChan->setContentsMargins(16, 8, 16, 8);

    QPushButton* nutXemChiTiet = new QPushButton("📊  Mở module Thống kê quá hạn", thanhChan);
    nutXemChiTiet->setCursor(Qt::PointingHandCursor);
    nutXemChiTiet->setFixedHeight(40);
    nutXemChiTiet->setStyleSheet(
        "QPushButton {"
        "  background-color: #1E3A8A;"
        "  color: #FFFFFF;"
        "  border: none;"
        "  border-radius: 8px;"
        "  font-weight: bold;"
        "  font-size: 13px;"
        "}"
        "QPushButton:hover { background-color: #2563EB; }"
        "QPushButton:pressed { background-color: #1D4ED8; }"
    );

    connect(nutXemChiTiet, &QPushButton::clicked, this, [this]() {
        emit yeuCauMoTabQuaHan();
        accept();
    });

    boCucChan->addWidget(nutXemChiTiet);

    boCucKhung->addWidget(thanhTieuDe);
    boCucKhung->addWidget(cuonDanhSach, 1);
    boCucKhung->addWidget(thanhChan);

    boCucGoc->addWidget(khungChinh);

    capNhatDanhSach();
}

void PopupThongBao::capNhatDanhSach() {
    // Xoá các card cũ
    QLayoutItem* child;
    while ((child = boCucDanhSach->takeAt(0)) != nullptr) {
        if (child->widget()) {
            child->widget()->deleteLater();
        }
        delete child;
    }

    auto danhSachQuáHan = quanLy.getOverdueDetails();
    int soLuong = static_cast<int>(danhSachQuáHan.size());

    if (nhanTieuDePhu) {
        nhanTieuDePhu->setText(QString("Hôm nay có %1 trường hợp mượn quá hạn").arg(soLuong));
    }

    if (soLuong == 0) {
        QWidget* vungTrong = new QWidget();
        QVBoxLayout* boCucTrong = new QVBoxLayout(vungTrong);
        boCucTrong->setContentsMargins(20, 40, 20, 40);
        boCucTrong->setAlignment(Qt::AlignCenter);

        QLabel* nhanIcon = new QLabel("🎉", vungTrong);
        nhanIcon->setStyleSheet("font-size: 40px; background: transparent; border: none;");

        QLabel* nhanChu = new QLabel("Không có lượt mượn nào quá hạn!", vungTrong);
        nhanChu->setStyleSheet("color: #10B981; font-size: 14px; font-weight: bold; background: transparent; border: none;");

        boCucTrong->addWidget(nhanIcon, 0, Qt::AlignCenter);
        boCucTrong->addWidget(nhanChu, 0, Qt::AlignCenter);

        boCucDanhSach->addWidget(vungTrong);
    } else {
        for (const auto& detail : danhSachQuáHan) {
            boCucDanhSach->addWidget(taoTheQuaHan(detail));
        }
    }
}

QWidget* PopupThongBao::taoTheQuaHan(const OverdueDetail& detail) {
    QFrame* card = new QFrame();
    card->setStyleSheet(
        "QFrame {"
        "  background-color: #FFFFFF;"
        "  border: 1px solid #E2E8F0;"
        "  border-radius: 12px;"
        "}"
        "QFrame:hover {"
        "  border-color: #FCA5A5;"
        "  background-color: #FFF5F5;"
        "}"
    );

    QHBoxLayout* boCucThe = new QHBoxLayout(card);
    boCucThe->setContentsMargins(14, 12, 14, 12);
    boCucThe->setSpacing(12);

    // Icon Avatar
    QLabel* nhanAvatar = new QLabel("👤", card);
    nhanAvatar->setFixedSize(40, 40);
    nhanAvatar->setAlignment(Qt::AlignCenter);
    nhanAvatar->setStyleSheet(
        "QLabel {"
        "  background-color: #FFE4E6;"
        "  color: #E11D48;"
        "  border-radius: 20px;"
        "  font-size: 20px;"
        "  border: none;"
        "}"
    );

    // Context Info
    QVBoxLayout* boCucThongTin = new QVBoxLayout();
    boCucThongTin->setSpacing(3);

    // Ten nguoi muon + SDT
    QString tenVaSdt = QString::fromStdString(detail.borrowerName) +
                       " (" + QString::fromStdString(detail.borrowerPhone) + ")";
    QLabel* nhanNguoiMuon = new QLabel(tenVaSdt, card);
    nhanNguoiMuon->setStyleSheet("color: #0F172A; font-weight: bold; font-size: 13px; background: transparent; border: none;");

    // Ten sach + Ma sach
    QString tenSachVaMa = "📚 " + QString::fromStdString(detail.bookTitle) +
                          " [" + QString::fromStdString(detail.bookId) + "]";
    QLabel* nhanSach = new QLabel(tenSachVaMa, card);
    nhanSach->setStyleSheet("color: #475569; font-size: 12px; background: transparent; border: none;");
    nhanSach->setWordWrap(true);

    // Han tra + Badge Qua han
    QHBoxLayout* boCucHanTra = new QHBoxLayout();
    boCucHanTra->setSpacing(8);

    QLabel* nhanHanTra = new QLabel("🗓️ Hạn: " + QString::fromStdString(detail.dueDate.toString()), card);
    nhanHanTra->setStyleSheet("color: #64748B; font-size: 11px; background: transparent; border: none;");

    QLabel* nhanBadgeQuaHan = new QLabel(QString("Quá hạn %1 ngày").arg(detail.daysOverdue), card);
    nhanBadgeQuaHan->setStyleSheet(
        "QLabel {"
        "  background-color: #FEE2E2;"
        "  color: #B91C1C;"
        "  font-size: 11px;"
        "  font-weight: bold;"
        "  border-radius: 6px;"
        "  padding: 2px 8px;"
        "  border: none;"
        "}"
    );

    boCucHanTra->addWidget(nhanHanTra);
    boCucHanTra->addWidget(nhanBadgeQuaHan);
    boCucHanTra->addStretch();

    boCucThongTin->addWidget(nhanNguoiMuon);
    boCucThongTin->addWidget(nhanSach);
    boCucThongTin->addLayout(boCucHanTra);

    boCucThe->addWidget(nhanAvatar, 0, Qt::AlignTop);
    boCucThe->addLayout(boCucThongTin, 1);

    return card;
}


// ============================================================================
// NÚT CHUÔNG THÔNG BÁO (NOTIFICATION BELL BUTTON WITH BADGE)
// ============================================================================

NutThongBao::NutThongBao(LibraryManager& manager, QWidget* parent)
    : QPushButton(parent), quanLy(manager)
{
    setFixedSize(42, 42);
    setCursor(Qt::PointingHandCursor);
    setText("🔔");
    setToolTip("Thông báo quá hạn");

    setStyleSheet(
        "QPushButton {"
        "  background-color: #F1F5F9;"
        "  color: #1E293B;"
        "  border: 1px solid #CBD5E1;"
        "  border-radius: 21px;"
        "  font-size: 18px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #E2E8F0;"
        "  border-color: #94A3B8;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #CBD5E1;"
        "}"
    );

    nhanBadge = new QLabel(this);
    nhanBadge->setAlignment(Qt::AlignCenter);
    nhanBadge->setStyleSheet(
        "QLabel {"
        "  background-color: #EF4444;"
        "  color: #FFFFFF;"
        "  font-size: 10px;"
        "  font-weight: bold;"
        "  border-radius: 9px;"
        "  border: 1px solid #FFFFFF;"
        "}"
    );
    nhanBadge->setFixedSize(18, 18);
    nhanBadge->move(22, 2);
    nhanBadge->hide();

    popupThongBao = new PopupThongBao(quanLy, this);
    connect(popupThongBao, &PopupThongBao::yeuCauMoTabQuaHan, this, &NutThongBao::yeuCauMoTabQuaHan);

    connect(this, &QPushButton::clicked, this, &NutThongBao::xuLyHienPopup);

    quanLy.attach(this);
    capNhatBadge();
}

NutThongBao::~NutThongBao() {
    quanLy.detach(this);
}

void NutThongBao::update() {
    capNhatBadge();
    if (popupThongBao && popupThongBao->isVisible()) {
        popupThongBao->capNhatDanhSach();
    }
}

void NutThongBao::capNhatBadge() {
    auto danhSachQuáHan = quanLy.getOverdueDetails();
    int soLuong = static_cast<int>(danhSachQuáHan.size());

    if (soLuong > 0) {
        nhanBadge->setText(soLuong > 99 ? "99+" : QString::number(soLuong));
        nhanBadge->show();
    } else {
        nhanBadge->hide();
    }
}

void NutThongBao::xuLyHienPopup() {
    popupThongBao->capNhatDanhSach();

    // Tinh toan vi tri popup ngay duoi nut chuong
    QPoint viTriGlobal = mapToGlobal(QPoint(0, height() + 6));
    
    // Dam bao popup khong bi tran man hinh
    QScreen* screen = QGuiApplication::primaryScreen();
    if (screen) {
        QRect screenGeo = screen->availableGeometry();
        if (viTriGlobal.x() + popupThongBao->width() > screenGeo.right()) {
            viTriGlobal.setX(screenGeo.right() - popupThongBao->width() - 10);
        }
    }

    popupThongBao->move(viTriGlobal);
    popupThongBao->exec();
}
