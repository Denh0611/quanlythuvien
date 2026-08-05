#include <QApplication>
#include <QStyleFactory>
#include <QPalette>
#include <QColor>
#include "library/LibraryManager.h"
#include "ui/LoginWindow.h"
#include "ui/CuaSoChinh.h"

// ---------------------------------------------------------------------
// BUG FIX (toan cuc): ep toan bo ung dung dung theme SANG co dinh.
//
// Nguyen nhan goc cua loi "chu bi trung mau / trang de trang" xay ra
// o nhieu man hinh khac nhau (bang du lieu, o nhap lieu, hop thoai loi,
// hop thoai luu file PDF...): cac widget CHUA duoc style rieng se tu
// dong lay theo theme cua he dieu hanh. Neu Windows dang bat Dark Mode,
// Qt se cho chu mau trang - nhung nhieu cho trong code lai ep cung nen
// mau trang (background: white) ma quen dat mau chu -> chu trang tren
// nen trang, khong doc duoc.
//
// Cach xu ly ban vung nhat la KHOA CUNG mot bang mau (palette) sang,
// tuong phan ro rang ngay tu main(), ap dung cho toan bo QApplication.
// Nho vay moi hop thoai mac dinh cua Qt (QMessageBox, QFileDialog khi
// khong dung native dialog, tooltip, menu chuot phai, ...) deu tu dong
// hien thi dung mau du nguoi dung dang bat Dark Mode hay Light Mode.
// ---------------------------------------------------------------------
static void apDungThemeSangCoDinh() {
    QApplication::setStyle(QStyleFactory::create("Fusion"));

    QPalette bangMauSang;
    bangMauSang.setColor(QPalette::Window,          QColor(248, 250, 248));
    bangMauSang.setColor(QPalette::WindowText,      QColor(33, 33, 33));
    bangMauSang.setColor(QPalette::Base,            QColor(255, 255, 255));
    bangMauSang.setColor(QPalette::AlternateBase,   QColor(245, 245, 245));
    bangMauSang.setColor(QPalette::ToolTipBase,     QColor(255, 255, 225));
    bangMauSang.setColor(QPalette::ToolTipText,     QColor(33, 33, 33));
    bangMauSang.setColor(QPalette::Text,            QColor(33, 33, 33));
    bangMauSang.setColor(QPalette::Button,          QColor(240, 240, 240));
    bangMauSang.setColor(QPalette::ButtonText,      QColor(33, 33, 33));
    bangMauSang.setColor(QPalette::BrightText,      QColor(220, 38, 38));
    bangMauSang.setColor(QPalette::Link,            QColor(21, 101, 192));
    bangMauSang.setColor(QPalette::Highlight,       QColor(21, 101, 192));
    bangMauSang.setColor(QPalette::HighlightedText, QColor(255, 255, 255));
    bangMauSang.setColor(QPalette::PlaceholderText, QColor(140, 140, 140));

    // Trang thai vo hieu hoa (disabled) cung phai co do tuong phan hop ly
    bangMauSang.setColor(QPalette::Disabled, QPalette::WindowText, QColor(150, 150, 150));
    bangMauSang.setColor(QPalette::Disabled, QPalette::Text,       QColor(150, 150, 150));
    bangMauSang.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(150, 150, 150));

    QApplication::setPalette(bangMauSang);
}

int main(int argc, char *argv[]) {
    QApplication ungDung(argc, argv);

    QApplication::setOrganizationName("HeThongThuVien");
    QApplication::setApplicationName("BangDieuKhienChinh");

    apDungThemeSangCoDinh();

    LibraryManager quanLyThuVien;
    quanLyThuVien.createSampleData();

    LoginWindow* cuaSoDangNhap = new LoginWindow(quanLyThuVien);

    QObject::connect(cuaSoDangNhap, &LoginWindow::loginSuccess, [&](User* nguoiDung) {
        CuaSoChinh* cuaSoChinh = new CuaSoChinh(nguoiDung, quanLyThuVien);
        cuaSoChinh->showMaximized();

        QObject::connect(cuaSoChinh, &CuaSoChinh::yeuCauDangXuat, [=]() {
            cuaSoChinh->deleteLater();
            cuaSoDangNhap->show();
            cuaSoDangNhap->findChild<QLineEdit*>("passwordEdit")->clear();
        });
    });

    cuaSoDangNhap->show();

    return ungDung.exec();
}