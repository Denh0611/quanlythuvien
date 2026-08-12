#ifndef THONGKEBAOCAOWIDGET_H
#define THONGKEBAOCAOWIDGET_H

#include <QWidget>
#include <QStackedWidget>
#include <QTableWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QScrollArea>
#include <QFileDialog>
#include <QMessageBox>
#include "library/LibraryManager.h"
#include "patterns/Observer.h"

class ThongKeBaoCaoWidget : public QWidget, public Observer {
    Q_OBJECT

public:
    explicit ThongKeBaoCaoWidget(LibraryManager& manager, QWidget* cha = nullptr);
    ~ThongKeBaoCaoWidget();

    void update() override;

public slots:
    void chuyenTabTongQuan();
    void chuyenTabDangMuon();
    void chuyenTabQuaHan();
    void chuyenTabXuatBaoCao();

private slots:
    void xuLyXuatBaoCao();
    void lamMoiDuLieu();

private:
    void thietLapGiaoDien();
    QWidget* taoTabTongQuan();
    QWidget* taoTabDangMuon();
    QWidget* taoTabQuaHan();
    QWidget* taoTabXuatBaoCao();

    void capNhatTongQuan();
    void capNhatBangDangMuon();
    void capNhatBangQuaHan();

    QWidget* taoTheThongKe(const QString& tieuDe, const QString& giaTri,
                           const QString& bieuTuong, const QString& mauNen);

    QString styleTab(bool active);
    QString styleNut(const QString& mauChinh);
    QString styleTable();

    LibraryManager& quanLy;

    QPushButton* nutTabTongQuan;
    QPushButton* nutTabDangMuon;
    QPushButton* nutTabQuaHan;
    QPushButton* nutTabXuatBaoCao;
    QStackedWidget* vungNoi;

    QLabel* nhanTongSach;
    QLabel* nhanSachCoSan;
    QLabel* nhanDangMuon;
    QLabel* nhanNguoiMuon;
    QLabel* nhanTopMuon;
    QLabel* nhanTienPhat;

    QTableWidget* bangDangMuon;

    QTableWidget* bangQuaHan;
};

#endif
