#ifndef ADDEDITBOOKDIALOG_H
#define ADDEDITBOOKDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include "models/Book.h"

class AddEditBookDialog : public QDialog {
    Q_OBJECT
public:
    explicit AddEditBookDialog(QWidget* parent = nullptr, const Book* bookToEdit = nullptr);
    Book getBookData() const;

private slots:
    void onSaveClicked();

private:
    QLineEdit* editId;
    QLineEdit* editTitle;
    QLineEdit* editAuthor;
    QLineEdit* editCategory;
    QLineEdit* editPublisher;
    QLineEdit* editDescription;
    QSpinBox* spinYear;
    QSpinBox* spinQuantity;
    QPushButton* btnSave;
    QPushButton* btnCancel;
    bool isEditMode;

    void setupUI();
};

#endif