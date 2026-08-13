#ifndef THONGBAOQUAHANWIDGET_H
#define THONGBAOQUAHANWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QFrame>
#include <vector>
#include "library/LibraryManager.h"
#include "patterns/Observer.h"

class PopupThongBao : public QDialog {
    Q_OBJECT

public:
    explicit PopupThongBao(LibraryManager& manager, QWidget* parent = nullptr);
    ~PopupThongBao() = default;

    void capNhatDanhSach();

signals:
    void yeuCauMoTabQuaHan();

private:
    LibraryManager& quanLy;
    QVBoxLayout* boCucDanhSach;
    QLabel* nhanTieuDePhu;

    QWidget* taoTheQuaHan(const OverdueDetail& detail);
};

class NutThongBao : public QPushButton, public Observer {
    Q_OBJECT

public:
    explicit NutThongBao(LibraryManager& manager, QWidget* parent = nullptr);
    ~NutThongBao();

    void update() override;
    void capNhatBadge();

signals:
    void yeuCauMoTabQuaHan();

private slots:
    void xuLyHienPopup();

private:
    LibraryManager& quanLy;
    QLabel* nhanBadge;
    PopupThongBao* popupThongBao;
};

#endif // THONGBAOQUAHANWIDGET_H
