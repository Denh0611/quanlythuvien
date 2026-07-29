#ifndef BOOKFORMWIDGET_H
#define BOOKFORMWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QString>
#include "models/Book.h"
#include "library/LibraryManager.h"

class BookFormWidget : public QWidget {
    Q_OBJECT
public:
    explicit BookFormWidget(QWidget *parent = nullptr, Book* bookToEdit = nullptr);
    Book getBookData() const;
    void setLibraryManager(LibraryManager* manager);
    void setStatus(bool success, const QString& text); // Hàm hiển thị CHỮ thông báo

signals:
    void formClosed();
    void saveRequested(Book book);

private slots:
    void onUploadImageClicked();
    void onRemoveImageClicked();
    void onSaveClicked();
    void onCancelClicked();
    void onIdTextChanged(const QString &text);

private:
    LibraryManager* libraryManager;
    QLabel *lblImage;
    QPushButton *btnUpload;
    QPushButton *btnRemoveImage;

    QLineEdit *txtId;
    QLineEdit *txtTitle;
    QLineEdit *txtAuthor;
    QLineEdit *txtCategory;
    QLineEdit *txtPublisher;
    QSpinBox *spinYear;
    QSpinBox *spinQuantity;

    QLabel *lblIdStatus;
    QLabel *lblSubmitStatus; // Nhãn để chứa dòng chữ thông báo
    QPushButton *btnSave;
    QPushButton *btnCancel;

    QString currentImagePath;
    bool isEditMode;

    void setupUI();
    void resetForm();
};

#endif // BOOKFORMWIDGET_H