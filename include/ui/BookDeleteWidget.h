#ifndef BOOKDELETEWIDGET_H
#define BOOKDELETEWIDGET_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include "library/LibraryManager.h"

class BookDeleteWidget : public QWidget {
    Q_OBJECT
public:
    explicit BookDeleteWidget(LibraryManager& manager, QWidget *parent = nullptr);

signals:
    void formClosed();

private slots:
    void onSearchClicked();
    void onDeleteClicked();
    void onCloseClicked();

private:
    LibraryManager& quanLyThuVien;
    QLineEdit *txtSearchId;
    QPushButton *btnSearch;
    QPushButton *btnClose;
    
    QLabel *lblStatus; // Dòng chữ thông báo trạng thái (Không dùng Pop-up)

    QWidget *cardWidget;
    QLabel *lblBookTitle;
    QLabel *lblBookDetails;
    QPushButton *btnDelete;

    QString currentBookId;

    void setupUI();
    void clearCard();
};

#endif // BOOKDELETEWIDGET_H