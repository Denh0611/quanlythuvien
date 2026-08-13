#ifndef BOOKSEARCHWIDGET_H
#define BOOKSEARCHWIDGET_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QLabel>
#include "library/LibraryManager.h"
#include "patterns/Observer.h"

class BookSearchWidget : public QWidget, public Observer {
    Q_OBJECT
public:
    explicit BookSearchWidget(LibraryManager& manager, QWidget *parent = nullptr);
    ~BookSearchWidget();

    void update() override;

signals:
    void formClosed();

private slots:
    void onSearchClicked();
    void onShowAllClicked();
    void onCloseClicked();
    void onBookDoubleClicked(int row, int column);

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

#endif