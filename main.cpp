#include <QApplication>
#include <QStyleFactory>
#include <QPalette>
#include <QColor>
#include "library/LibraryManager.h"
#include "ui/LoginWindow.h"
#include "ui/CuaSoChinh.h"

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