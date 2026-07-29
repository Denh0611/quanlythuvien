#include <QApplication>
#include "library/LibraryManager.h"
#include "ui/LoginWindow.h"
#include "ui/CuaSoChinh.h"

int main(int argc, char *argv[]) {
    QApplication ungDung(argc, argv);

    QApplication::setOrganizationName("HeThongThuVien");
    QApplication::setApplicationName("BangDieuKhienChinh");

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