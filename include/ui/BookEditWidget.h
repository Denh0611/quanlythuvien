#ifndef BOOKEDITWIDGET_H
#define BOOKEDITWIDGET_H

#include <QWidget>
#include <QLineEdit>
#include <QTableWidget>
#include <QSpinBox>
#include <QPushButton>
#include <QLabel>
#include "library/LibraryManager.h"
#include "models/Book.h"

class BookEditWidget : public QWidget {
    Q_OBJECT
public:
    explicit BookEditWidget(LibraryManager& manager, QWidget *parent = nullptr);

signals:
    void formClosed();

private slots:
    void onSearchTextChanged(const QString &text);
    void onBookSelected(int row, int column);
    void onSaveClicked();
    void onRevertClicked();
    void onCloseClicked();

private:
    LibraryManager& quanLyThuVien;
    
    QLineEdit *txtLiveSearch;
    QTableWidget *tableBooks;

    QWidget *formContainer;
    QLineEdit *txtId;
    QLineEdit *txtTitle;
    QLineEdit *txtAuthor;
    QLineEdit *txtCategory;
    QLineEdit *txtPublisher;
    QSpinBox *spinYear;
    QSpinBox *spinQuantity;

    QLabel *lblSubmitStatus; // Dòng chữ báo trạng thái (Không Pop-up)
    QPushButton *btnSave;
    QPushButton *btnRevert;
    QPushButton *btnClose;

    Book currentBook; 

    void setupUI();
    void loadTableData(const QString& keyword = "");
    void loadForm(const Book& book);
    void clearForm();
    void setStatus(bool success, const QString& text); // Hàm set chữ thông báo
};

#endif // BOOKEDITWIDGET_H