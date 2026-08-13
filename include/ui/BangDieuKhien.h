#ifndef BANGDIEUKHIENH
#define BANGDIEUKHIENH

#include <QWidget>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QStringList>
#include <QString>

class BangDieuKhien : public QWidget {
    Q_OBJECT
public:
    explicit BangDieuKhien(const QString& tenDangNhap, QWidget* cha = nullptr);

signals:

    void chucNangDuocChon(const QString& bieuTuong, const QString& tenChucNang);

public slots:
    void themTruyCapMoi(const QString& bieuTuong, const QString& tenChucNang);

private:
    void khoiTaoGiaoDien();
    void docLichSu();
    void ghiLichSu();
    void lamMoiGiaoDien();

    QVBoxLayout* boCucChinh;
    QGridLayout* luoiChucNang;
    QStringList danhSachLichSu;
    QString tenTaiKhoan;
};

#endif