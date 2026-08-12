#include "ui/AddEditBookDialog.h"

AddEditBookDialog::AddEditBookDialog(QWidget* parent, const Book* bookToEdit)
    : QDialog(parent), isEditMode(bookToEdit != nullptr) {
    setupUI();

    if (isEditMode && bookToEdit) {
        setWindowTitle("Sửa Thông Tin Sách");
        editId->setText(QString::fromStdString(bookToEdit->getId()));
        editId->setEnabled(false);
        editTitle->setText(QString::fromStdString(bookToEdit->getTitle()));
        editAuthor->setText(QString::fromStdString(bookToEdit->getAuthor()));
        editCategory->setText(QString::fromStdString(bookToEdit->getCategory()));
        editPublisher->setText(QString::fromStdString(bookToEdit->getPublisher()));
        editDescription->setText(QString::fromStdString(bookToEdit->getDescription()));
        spinYear->setValue(bookToEdit->getYear());
        spinQuantity->setValue(bookToEdit->getQuantity());
    } else {
        setWindowTitle("Thêm Sách Mới");
    }
}

void AddEditBookDialog::setupUI() {
    setMinimumWidth(400);
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    auto addRow = [&](const QString& labelText, QWidget* widget) {
        QHBoxLayout* row = new QHBoxLayout();
        QLabel* lbl = new QLabel(labelText, this);
        lbl->setFixedWidth(110);
        row->addWidget(lbl);
        row->addWidget(widget);
        mainLayout->addLayout(row);
    };

    editId = new QLineEdit(this);
    editTitle = new QLineEdit(this);
    editAuthor = new QLineEdit(this);
    editCategory = new QLineEdit(this);
    editPublisher = new QLineEdit(this);
    editDescription = new QLineEdit(this);

    spinYear = new QSpinBox(this);
    spinYear->setRange(1800, 2100);
    spinYear->setValue(2026);

    spinQuantity = new QSpinBox(this);
    spinQuantity->setRange(1, 9999);
    spinQuantity->setValue(1);

    addRow("Mã sách:", editId);
    addRow("Tên sách:", editTitle);
    addRow("Tác giả:", editAuthor);
    addRow("Thể loại:", editCategory);
    addRow("Nhà xuất bản:", editPublisher);
    addRow("Mô tả sách:", editDescription);
    addRow("Năm xuất bản:", spinYear);
    addRow("Số lượng:", spinQuantity);

    QHBoxLayout* btnLayout = new QHBoxLayout();
    btnSave = new QPushButton("Lưu", this);
    btnCancel = new QPushButton("Hủy", this);

    btnLayout->addStretch();
    btnLayout->addWidget(btnSave);
    btnLayout->addWidget(btnCancel);
    mainLayout->addLayout(btnLayout);

    connect(btnSave, &QPushButton::clicked, this, &AddEditBookDialog::onSaveClicked);
    connect(btnCancel, &QPushButton::clicked, this, &QDialog::reject);
}

void AddEditBookDialog::onSaveClicked() {
    if (editId->text().trimmed().isEmpty() || editTitle->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Cảnh báo", "Vui lòng nhập đầy đủ Mã sách và Tên sách!");
        return;
    }
    accept();
}

Book AddEditBookDialog::getBookData() const {
    return Book(
        editId->text().trimmed().toStdString(),
        editTitle->text().trimmed().toStdString(),
        editAuthor->text().trimmed().toStdString(),
        editCategory->text().trimmed().toStdString(),
        editPublisher->text().trimmed().toStdString(),
        spinYear->value(),
        spinQuantity->value(),
        editDescription->text().trimmed().toStdString()
    );
}