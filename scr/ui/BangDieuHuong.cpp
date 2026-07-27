#include "ui/BangDieuHuong.h"
#include <QHeaderView>

BangDieuHuong::BangDieuHuong(bool isAdmin, QWidget* cha)
    : QWidget(cha), isAdmin(isAdmin)
{
    khoiTaoGiaoDien();
}

void BangDieuHuong::khoiTaoGiaoDien() {
    boCucChinh = new QVBoxLayout(this);
    boCucChinh->setContentsMargins(0, 0, 0, 0);

    cayChucNang = new QTreeWidget(this);
    cayChucNang->setHeaderHidden(true);
    cayChucNang->setIndentation(20);
    cayChucNang->setAnimated(true);

    cayChucNang->setStyleSheet(
        "QTreeWidget {"
        "   background-color: #FFFFFF;"
        "   border: none;"
        "   border-right: 1px solid #D1D5DB;"
        "   color: #4B5563;"
        "   font-size: 14px;"
        "}"
        "QTreeWidget::item {"
        "   padding: 10px;"
        "   border-radius: 5px;"
        "   margin: 2px 10px;"
        "}"
        "QTreeWidget::item:hover {"
        "   background-color: #E8F5E9;"
        "   color: #1B5E20;"
        "}"
        "QTreeWidget::item:selected {"
        "   background-color: #2E7D32;"
        "   color: #FFFFFF;"
        "}"
    );

    // Các nhóm chức năng cơ bản
    themNhomChucNang("Dịch vụ sách", "📚",
        {"Tìm sách", "Thêm sách", "Xóa sách", "Sửa thông tin sách"},
        {"🔍", "➕", "🗑️", "✏️"});

    themNhomChucNang("Mượn sách", "📋",
        {"Tìm phiếu mượn", "Thêm phiếu mượn", "Xóa phiếu mượn", "Sửa phiếu mượn"},
        {"🔍", "➕", "🗑️", "✏️"});

    themNhomChucNang("Mượn / Trả sách", "🔄",
        {"Mượn sách", "Trả sách"},
        {"📤", "📥"});

    themNhomChucNang("Thống kê và báo cáo", "📊",
        {"Tổng quan thống kê", "Sách đang được mượn", "Sách quá hạn", "Xuất báo cáo"},
        {"📋", "📖", "⚠️", "📤"});

    // Nếu là admin, thêm nhóm Quản lý hệ thống
    if (isAdmin) {
        themNhomChucNang("Quản lý hệ thống", "⚙️",
            {"Thêm tài khoản"},
            {"👤"});
    }

    boCucChinh->addWidget(cayChucNang);

    connect(cayChucNang, &QTreeWidget::itemClicked, this, &BangDieuHuong::xuLyChonNhanh);
}

void BangDieuHuong::themNhomChucNang(const QString& tenNhom, const QString& bieuTuong, const QStringList& danhSachCon, const QStringList& danhSachBieuTuongCon) {
    QTreeWidgetItem* mucGoc = new QTreeWidgetItem(cayChucNang);
    mucGoc->setText(0, bieuTuong + " " + tenNhom);
    mucGoc->setData(0, Qt::UserRole, bieuTuong);

    for (int chiSo = 0; chiSo < danhSachCon.size(); ++chiSo) {
        QTreeWidgetItem* mucCon = new QTreeWidgetItem(mucGoc);
        QString tenCon = danhSachCon[chiSo];
        QString bieuTuongCon = danhSachBieuTuongCon[chiSo];

        mucCon->setText(0, bieuTuongCon + " " + tenCon);
        mucCon->setData(0, Qt::UserRole, bieuTuongCon);
        mucCon->setData(0, Qt::UserRole + 1, tenCon);
    }
}

void BangDieuHuong::xuLyTimKiem(const QString& tuKhoa) {
    QString tuKhoaInThuong = tuKhoa.toLower();

    for (int chiSoGoc = 0; chiSoGoc < cayChucNang->topLevelItemCount(); ++chiSoGoc) {
        QTreeWidgetItem* mucGoc = cayChucNang->topLevelItem(chiSoGoc);
        bool coMucConPhuHop = false;

        for (int chiSoCon = 0; chiSoCon < mucGoc->childCount(); ++chiSoCon) {
            QTreeWidgetItem* mucCon = mucGoc->child(chiSoCon);
            QString tenChucNang = mucCon->data(0, Qt::UserRole + 1).toString();
            if (tenChucNang.toLower().contains(tuKhoaInThuong)) {
                mucCon->setHidden(false);
                coMucConPhuHop = true;
            } else {
                mucCon->setHidden(true);
            }
        }

        if (coMucConPhuHop || mucGoc->text(0).toLower().contains(tuKhoaInThuong)) {
            mucGoc->setHidden(false);
            if (!tuKhoa.isEmpty() && coMucConPhuHop) {
                mucGoc->setExpanded(true);
            }
        } else {
            mucGoc->setHidden(true);
        }
    }
}

void BangDieuHuong::xuLyChonNhanh(QTreeWidgetItem* mucDuocChon, int cot) {
    Q_UNUSED(cot);

    if (mucDuocChon->childCount() == 0) {
        QString bieuTuongCon = mucDuocChon->data(0, Qt::UserRole).toString();
        QString tenCon = mucDuocChon->data(0, Qt::UserRole + 1).toString();
        emit tinHieuChonChucNang(bieuTuongCon, tenCon);
    } else {
        mucDuocChon->setExpanded(!mucDuocChon->isExpanded());
    }
}