#include "ui/BangDieuKhien.h"
#include "ui/TheChucNang.h"
#include <QLabel>
#include <QSettings>
#include <QScrollArea>

BangDieuKhien::BangDieuKhien(const QString& tenDangNhap, QWidget* cha)
    : QWidget(cha), tenTaiKhoan(tenDangNhap) {
    khoiTaoGiaoDien();
    docLichSu();
    lamMoiGiaoDien();
}

void BangDieuKhien::khoiTaoGiaoDien() {
    boCucChinh = new QVBoxLayout(this);
    boCucChinh->setContentsMargins(40, 40, 40, 40);
    boCucChinh->setSpacing(20);

    QLabel* nhanTieuDe = new QLabel("Chức năng đã truy cập", this);
    QFont phongTieuDe = nhanTieuDe->font();
    phongTieuDe.setPointSize(20);
    phongTieuDe.setBold(true);
    nhanTieuDe->setFont(phongTieuDe);
    nhanTieuDe->setStyleSheet("color: #1F2937;");

    QScrollArea* vungCuon = new QScrollArea(this);
    vungCuon->setWidgetResizable(true);
    vungCuon->setFrameShape(QFrame::NoFrame);
    vungCuon->setStyleSheet(
        "QScrollArea { background: transparent; }"
        "QWidget#noiDungCuon { background: transparent; }"
    );

    QWidget* noiDungCuon = new QWidget();
    noiDungCuon->setObjectName("noiDungCuon");
    QVBoxLayout* boCucCuon = new QVBoxLayout(noiDungCuon);
    boCucCuon->setContentsMargins(0, 0, 0, 0);

    luoiChucNang = new QGridLayout();
    luoiChucNang->setSpacing(20);

    boCucCuon->addLayout(luoiChucNang);
    boCucCuon->addStretch();

    vungCuon->setWidget(noiDungCuon);

    boCucChinh->addWidget(nhanTieuDe);
    boCucChinh->addWidget(vungCuon);
}

void BangDieuKhien::docLichSu() {
    QSettings caiDatHeThong;
    QString khoaLuuTru = "LichSu_" + tenTaiKhoan;
    danhSachLichSu = caiDatHeThong.value(khoaLuuTru).toStringList();
}

void BangDieuKhien::ghiLichSu() {
    QSettings caiDatHeThong;
    QString khoaLuuTru = "LichSu_" + tenTaiKhoan;
    caiDatHeThong.setValue(khoaLuuTru, danhSachLichSu);
}

void BangDieuKhien::lamMoiGiaoDien() {
    QLayoutItem* phanTuGiaoDien;
    while ((phanTuGiaoDien = luoiChucNang->takeAt(0)) != nullptr) {
        delete phanTuGiaoDien->widget();
        delete phanTuGiaoDien;
    }

    int chiSoHang = 0;
    int chiSoCot = 0;

    for (const QString& chuoiDuLieu : danhSachLichSu) {
        QStringList mangTach = chuoiDuLieu.split("|");
        if (mangTach.size() == 2) {
            TheChucNang* theMoi = new TheChucNang(mangTach[0], mangTach[1], this);
            theMoi->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

            // Kết nối tín hiệu clicked của card để emit chucNangDuocChon
            connect(theMoi, &TheChucNang::clicked, [this, mangTach]() {
                emit chucNangDuocChon(mangTach[0], mangTach[1]);
            });

            luoiChucNang->addWidget(theMoi, chiSoHang, chiSoCot);

            chiSoCot++;
            if (chiSoCot >= 3) {
                chiSoCot = 0;
                chiSoHang++;
            }
        }
    }
}

void BangDieuKhien::themTruyCapMoi(const QString& bieuTuong, const QString& tenChucNang) {
    QString duLieuGop = bieuTuong + "|" + tenChucNang;

    danhSachLichSu.removeAll(duLieuGop);
    danhSachLichSu.prepend(duLieuGop);

    while (danhSachLichSu.size() > 9) {
        danhSachLichSu.removeLast();
    }

    ghiLichSu();
    lamMoiGiaoDien();
}