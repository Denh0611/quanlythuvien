#include "ui/LoginWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QAction>
#include <QKeyEvent>
#include <QPainter>
#include <QPixmap>

LoginWindow::LoginWindow(LibraryManager& manager, QWidget* parent)
    : QDialog(parent), quanLyThuVien(manager), nguoiDungHienTai(nullptr)
{
    setWindowFlags(Qt::Window | Qt::WindowMinMaxButtonsHint | Qt::WindowCloseButtonHint);
    
    thietLapGiaoDien();

    hieuUngMo = new QPropertyAnimation(this, "windowOpacity");
    hieuUngMo->setDuration(300);
    hieuUngMo->setStartValue(0.0);
    hieuUngMo->setEndValue(1.0);
}

LoginWindow::~LoginWindow()
{
    delete hieuUngMo;
}

QIcon LoginWindow::taoIconTuEmoji(const QString& bieuTuong)
{
    QPixmap anh(32, 32);
    anh.fill(Qt::transparent);
    QPainter thoVe(&anh);
    QFont phong = thoVe.font();
    phong.setPointSize(16);
    thoVe.setFont(phong);
    thoVe.drawText(anh.rect(), Qt::AlignCenter, bieuTuong);
    return QIcon(anh);
}

void LoginWindow::thietLapGiaoDien()
{
    setWindowTitle("Library Management System");
    setMinimumSize(1000, 600);
    
    // Main Background
    setStyleSheet("QDialog { background: #F8FAF8; }");

    QHBoxLayout* boCucChinh = new QHBoxLayout(this);
    boCucChinh->setContentsMargins(0, 0, 0, 0);

    QWidget* khungChua = new QWidget(this);
    khungChua->setFixedSize(1000, 600);
    khungChua->setObjectName("formContainer");
    khungChua->setStyleSheet("QWidget#formContainer { background: transparent; }");

    QHBoxLayout* boCucKhung = new QHBoxLayout(khungChua);
    boCucKhung->setContentsMargins(0, 0, 0, 0);
    boCucKhung->setSpacing(0);

    QWidget* bangTrai = taoBangTrai();
    boCucKhung->addWidget(bangTrai, 40);

    QWidget* bangPhai = taoBangPhai();
    boCucKhung->addWidget(bangPhai, 60);

    boCucChinh->addWidget(khungChua, 0, Qt::AlignCenter);
}

QWidget* LoginWindow::taoBangTrai()
{
    QWidget* bang = new QWidget(this);
    bang->setObjectName("leftPanel");
    bang->setStyleSheet(
        "QWidget#leftPanel {"
        "   background: #2E7D32;"
        "   border-top-left-radius: 10px;"
        "   border-bottom-left-radius: 10px;"
        "}"
    );

    QVBoxLayout* boCuc = new QVBoxLayout(bang);
    boCuc->setContentsMargins(40, 40, 40, 40);
    boCuc->setSpacing(15);

    QLabel* bieuTuong = new QLabel("📚", bang);
    bieuTuong->setAlignment(Qt::AlignCenter);
    QFont phongBieuTuong = bieuTuong->font();
    phongBieuTuong.setPointSize(48);
    bieuTuong->setFont(phongBieuTuong);
    bieuTuong->setStyleSheet("color: #FFFFFF;");

    QLabel* tenUngDung = new QLabel("LIBRARY MANAGER", bang);
    tenUngDung->setAlignment(Qt::AlignCenter);
    QFont phongTen = tenUngDung->font();
    phongTen.setPointSize(22);
    phongTen.setBold(true);
    tenUngDung->setFont(phongTen);
    tenUngDung->setStyleSheet("color: #FFFFFF;");

    QLabel* thongTinLienHe = new QLabel("Contact: +84 0793921488", bang);
    thongTinLienHe->setAlignment(Qt::AlignCenter);
    QFont phongLienHe = thongTinLienHe->font();
    phongLienHe.setPointSize(11);
    thongTinLienHe->setFont(phongLienHe);
    thongTinLienHe->setStyleSheet("color: #E8F5E9;");

    QFrame* duongKeMot = new QFrame(bang);
    duongKeMot->setFrameShape(QFrame::HLine);
    duongKeMot->setStyleSheet("background-color: #81C784; max-height: 1px; border: none;");

    QWidget* vungTinhNang = new QWidget(bang);
    QVBoxLayout* boCucTinhNang = new QVBoxLayout(vungTinhNang);
    boCucTinhNang->setContentsMargins(20, 5, 20, 5);
    boCucTinhNang->setSpacing(12);

    QStringList danhSachIcon = {"📚", "🔄", "👤", "📈", "🔒"};
    QStringList danhSachTen = {"Book Management", "Borrow & Return", "Reader Management", "Statistics & Reports", "Secure Login"};

    for (int i = 0; i < 5; ++i) {
        QWidget* dong = new QWidget(vungTinhNang);
        QHBoxLayout* boCucDong = new QHBoxLayout(dong);
        boCucDong->setContentsMargins(0, 0, 0, 0);
        boCucDong->setSpacing(15);
        
        QLabel* nhanIcon = new QLabel(danhSachIcon[i], dong);
        QFont phongIcon = nhanIcon->font();
        phongIcon.setPointSize(14);
        nhanIcon->setFont(phongIcon);
        
        QLabel* nhanTen = new QLabel(danhSachTen[i], dong);
        QFont phongChuTen = nhanTen->font();
        phongChuTen.setPointSize(11);
        nhanTen->setFont(phongChuTen);
        nhanTen->setStyleSheet("color: #FFFFFF;");
        
        boCucDong->addWidget(nhanIcon);
        boCucDong->addWidget(nhanTen);
        boCucDong->addStretch(1);
        
        boCucTinhNang->addWidget(dong);
    }

    QFrame* duongKeHai = new QFrame(bang);
    duongKeHai->setFrameShape(QFrame::HLine);
    duongKeHai->setStyleSheet("background-color: #81C784; max-height: 1px; border: none;");

    QLabel* phienBan = new QLabel("Version 1.0\n© 2026 Library Management", bang);
    phienBan->setAlignment(Qt::AlignCenter);
    QFont phongPhienBan = phienBan->font();
    phongPhienBan.setPointSize(10);
    phienBan->setFont(phongPhienBan);
    phienBan->setStyleSheet("color: #E8F5E9; margin-top: 5px;");

    boCuc->addStretch(1);
    boCuc->addWidget(bieuTuong, 0, Qt::AlignCenter);
    boCuc->addWidget(tenUngDung, 0, Qt::AlignCenter);
    boCuc->addWidget(thongTinLienHe, 0, Qt::AlignCenter);
    boCuc->addSpacing(5);
    boCuc->addWidget(duongKeMot);
    boCuc->addWidget(vungTinhNang, 0, Qt::AlignCenter);
    boCuc->addWidget(duongKeHai);
    boCuc->addWidget(phienBan, 0, Qt::AlignCenter);
    boCuc->addStretch(2);

    nhanBieuTuong = bieuTuong;
    nhanTenUngDung = tenUngDung;
    nhanMoTa = thongTinLienHe;
    nhanLienHe = phienBan;

    return bang;
}

QWidget* LoginWindow::taoBangPhai()
{
    QWidget* bang = new QWidget(this);
    bang->setObjectName("rightPanel");
    bang->setStyleSheet(
        "QWidget#rightPanel {"
        "   background: #F8FAF8;"
        "   border-top-right-radius: 10px;"
        "   border-bottom-right-radius: 10px;"
        "}"
    );

    QVBoxLayout* boCuc = new QVBoxLayout(bang);
    boCuc->setContentsMargins(60, 40, 60, 40);
    boCuc->setSpacing(18);

    QLabel* nhanDangNhap = new QLabel("Sign In", bang);
    nhanDangNhap->setAlignment(Qt::AlignLeft);
    QFont phongDangNhap = nhanDangNhap->font();
    phongDangNhap.setPointSize(28);
    phongDangNhap.setBold(true);
    nhanDangNhap->setFont(phongDangNhap);
    nhanDangNhap->setStyleSheet("color: #1F2937;");

    QLabel* moTaPhu = new QLabel("Please sign in using the account provided by the Administrator.", bang);
    moTaPhu->setWordWrap(true);
    QFont phongMoTaPhu = moTaPhu->font();
    phongMoTaPhu.setPointSize(12);
    moTaPhu->setFont(phongMoTaPhu);
    moTaPhu->setStyleSheet("color: #6B7280; margin-bottom: 10px;");

    QLabel* nhanNguoiDung = new QLabel("Username", bang);
    nhanNguoiDung->setStyleSheet("color: #4B5563; font-weight: 500;");

    oNhapTen = new QLineEdit(bang);
    oNhapTen->setPlaceholderText("Enter your username");
    oNhapTen->setObjectName("usernameEdit");
    oNhapTen->setMinimumHeight(44);
    oNhapTen->setStyleSheet(
        "QLineEdit#usernameEdit {"
        "   background: #FFFFFF;"
        "   border: 1px solid #D1D5DB;"
        "   border-radius: 8px;"
        "   padding: 8px 12px 8px 40px;"
        "   font-size: 14px;"
        "   color: #4B5563;"
        "}"
        "QLineEdit#usernameEdit:focus {"
        "   border-color: #2E7D32;"
        "}"
    );

    QAction* hanhDongNguoiDung = new QAction(this);
    hanhDongNguoiDung->setIcon(taoIconTuEmoji("👤"));
    oNhapTen->addAction(hanhDongNguoiDung, QLineEdit::LeadingPosition);

    QLabel* nhanMatKhau = new QLabel("Password", bang);
    nhanMatKhau->setStyleSheet("color: #4B5563; font-weight: 500;");

    oNhapMatKhau = new QLineEdit(bang);
    oNhapMatKhau->setPlaceholderText("Enter your password");
    oNhapMatKhau->setEchoMode(QLineEdit::Password);
    oNhapMatKhau->setObjectName("passwordEdit");
    oNhapMatKhau->setMinimumHeight(44);
    oNhapMatKhau->setStyleSheet(
        "QLineEdit#passwordEdit {"
        "   background: #FFFFFF;"
        "   border: 1px solid #D1D5DB;"
        "   border-radius: 8px;"
        "   padding: 8px 40px 8px 40px;"
        "   font-size: 14px;"
        "   color: #4B5563;"
        "}"
        "QLineEdit#passwordEdit:focus {"
        "   border-color: #2E7D32;"
        "}"
    );

    QAction* hanhDongKhoa = new QAction(this);
    hanhDongKhoa->setIcon(taoIconTuEmoji("🔒"));
    oNhapMatKhau->addAction(hanhDongKhoa, QLineEdit::LeadingPosition);

    hanhDongMatKhau = new QAction(this);
    hanhDongMatKhau->setIcon(taoIconTuEmoji("👁️"));
    oNhapMatKhau->addAction(hanhDongMatKhau, QLineEdit::TrailingPosition);
    connect(hanhDongMatKhau, &QAction::triggered, this, &LoginWindow::doiTrangThaiMatKhau);

    hopChonNho = new QCheckBox("Remember me", bang);
    hopChonNho->setStyleSheet("QCheckBox { color: #4B5563; font-size: 13px; }");

    nhanLoi = new QLabel(bang);
    nhanLoi->setStyleSheet("color: #DC2626; font-size: 13px;");
    nhanLoi->setWordWrap(true);
    nhanLoi->hide();

    nutDangNhap = new QPushButton("SIGN IN", bang);
    nutDangNhap->setObjectName("loginButton");
    nutDangNhap->setMinimumHeight(48);
    nutDangNhap->setCursor(Qt::PointingHandCursor);
    nutDangNhap->setStyleSheet(
        "QPushButton#loginButton {"
        "   background: #2E7D32;"
        "   color: #FFFFFF;"
        "   border: none;"
        "   border-radius: 8px;"
        "   font-size: 16px;"
        "   font-weight: bold;"
        "}"
        "QPushButton#loginButton:hover {"
        "   background: #1B5E20;"
        "}"
        "QPushButton#loginButton:pressed {"
        "   background: #145A1A;"
        "}"
        "QPushButton#loginButton:disabled {"
        "   background: #A5D6A7;"
        "}"
        "QPushButton#loginButton:focus {"
        "   outline: 2px solid #81C784;"
        "}"
    );

    connect(nutDangNhap, &QPushButton::clicked, this, &LoginWindow::xuLyDangNhap);
    connect(oNhapTen, &QLineEdit::textChanged, this, &LoginWindow::khiTenThayDoi);
    connect(oNhapMatKhau, &QLineEdit::textChanged, this, &LoginWindow::khiMatKhauThayDoi);

    boCuc->addWidget(nhanDangNhap);
    boCuc->addWidget(moTaPhu);
    boCuc->addSpacing(10);
    boCuc->addWidget(nhanNguoiDung);
    boCuc->addWidget(oNhapTen);
    boCuc->addSpacing(6);
    boCuc->addWidget(nhanMatKhau);
    boCuc->addWidget(oNhapMatKhau);
    boCuc->addWidget(hopChonNho);
    boCuc->addWidget(nhanLoi);
    boCuc->addStretch(1);
    boCuc->addWidget(nutDangNhap);

    return bang;
}

void LoginWindow::showEvent(QShowEvent* event)
{
    QDialog::showEvent(event);
    oNhapTen->setFocus();
    hieuUngMo->start();
}

void LoginWindow::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
        xuLyDangNhap();
        event->accept();
    } else if (event->key() == Qt::Key_Escape) {
        close();
        event->accept();
    } else {
        QDialog::keyPressEvent(event);
    }
}

// *** ĐÂY LÀ PHẦN ĐÃ SỬA ***
void LoginWindow::xuLyDangNhap()
{
    QString tenDangNhap = oNhapTen->text().trimmed();
    QString matKhau = oNhapMatKhau->text();

    if (tenDangNhap.isEmpty() || matKhau.isEmpty()) {
        hienThiLoi("Username and Password cannot be empty.");
        return;
    }

    User* nguoiDung = quanLyThuVien.authenticateUser(tenDangNhap.toStdString(), matKhau.toStdString());
    if (nguoiDung) {
        xoaLoi();
        nguoiDungHienTai = nguoiDung;
        emit loginSuccess(nguoiDung);
        accept();
    } else {
        hienThiLoi("Incorrect username or password.");
        // KHÔNG XÓA MẬT KHẨU, CHỈ FOCUS VÀ CHỌN TOÀN BỘ ĐỂ GÕ LẠI
        oNhapMatKhau->setFocus();
        oNhapMatKhau->selectAll();
    }
}
// *** KẾT THÚC PHẦN SỬA ***

void LoginWindow::doiTrangThaiMatKhau()
{
    if (oNhapMatKhau->echoMode() == QLineEdit::Password) {
        oNhapMatKhau->setEchoMode(QLineEdit::Normal);
        hanhDongMatKhau->setIcon(taoIconTuEmoji("🙈"));
    } else {
        oNhapMatKhau->setEchoMode(QLineEdit::Password);
        hanhDongMatKhau->setIcon(taoIconTuEmoji("👁️"));
    }
}

void LoginWindow::khiTenThayDoi(const QString& vanBan)
{
    Q_UNUSED(vanBan);
    xoaLoi();
}

void LoginWindow::khiMatKhauThayDoi(const QString& vanBan)
{
    Q_UNUSED(vanBan);
    xoaLoi();
}

void LoginWindow::hienThiLoi(const QString& thongBao)
{
    nhanLoi->setText(thongBao);
    nhanLoi->show();
}

void LoginWindow::xoaLoi()
{
    nhanLoi->hide();
    nhanLoi->clear();
}