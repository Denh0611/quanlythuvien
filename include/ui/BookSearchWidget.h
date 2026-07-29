#ifndef BOOKSEARCHWIDGET_H
#define BOOKSEARCHWIDGET_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QLabel>
#include "library/LibraryManager.h"

class BookSearchWidget : public QWidget {
    Q_OBJECT
public:
    explicit BookSearchWidget(LibraryManager& manager, QWidget *parent = nullptr);

signals:
    void formClosed();

private slots:
    void onSearchClicked();
    void onShowAllClicked();
    void onCloseClicked();
    void onBookDoubleClicked(int row, int column); // SỰ KIỆN MỚI: Bấm đúp để xem ảnh bìa

private:
    LibraryManager& quanLyThuVien;
    QLineEdit *txtSearch;
    QPushButton *btnSearch;
    QPushButton *btnShowAll;
    QPushButton *btnClose;
    QLabel *lblMessage; 
    QTableWidget *tableResults;

    void setupUI();
    void loadData(const QString& keyword = "");
};

#endif // BOOKSEARCHWIDGET_H