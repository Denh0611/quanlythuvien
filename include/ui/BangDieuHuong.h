#ifndef BANGDIEUHUONGH
#define BANGDIEUHUONGH

#include <QWidget>
#include <QTreeWidget>
#include <QVBoxLayout>
#include <QStringList>

class BangDieuHuong : public QWidget {
    Q_OBJECT
public:
    // Thêm tham số isAdmin mặc định là false
    explicit BangDieuHuong(bool isAdmin = false, QWidget* cha = nullptr);

signals:
    void tinHieuChonChucNang(const QString& bieuTuong, const QString& tenChucNang);

public slots:
    void xuLyTimKiem(const QString& tuKhoa);

private slots:
    void xuLyChonNhanh(QTreeWidgetItem* mucDuocChon, int cot);

private:
    void khoiTaoGiaoDien();
    void themNhomChucNang(const QString& tenNhom, const QString& bieuTuong, const QStringList& danhSachCon, const QStringList& danhSachBieuTuongCon);

    QTreeWidget* cayChucNang;
    QVBoxLayout* boCucChinh;
    bool isAdmin;
};

#endif