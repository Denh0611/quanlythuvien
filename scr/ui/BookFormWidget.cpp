#include "ui/BookFormWidget.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QFileDialog>
#include <QPixmap>
#include <QDir>
#include <QCoreApplication>
#include <QFileInfo>
#include <QDateTime>

BookFormWidget::BookFormWidget(QWidget *parent, Book* bookToEdit)
    : QWidget(parent), isEditMode(bookToEdit != nullptr), libraryManager(nullptr) {
    setupUI();

    if (isEditMode && bookToEdit) {
        txtId->setText(QString::fromStdString(bookToEdit->getId()));
        txtId->setReadOnly(true);
        // FIX: Bỏ padding dọc, dùng min-height để Qt tự canh giữa chữ
        txtId->setStyleSheet("QLineEdit { background-color: #ecf0f1; color: #7f8c8d; font-weight: bold; padding: 0px 10px; min-height: 35px; border: 1px solid #bdc3c7; border-radius: 5px; }");
        
        txtTitle->setText(QString::fromStdString(bookToEdit->getTitle()));
        txtAuthor->setText(QString::fromStdString(bookToEdit->getAuthor()));
        txtCategory->setText(QString::fromStdString(bookToEdit->getCategory()));
        txtPublisher->setText(QString::fromStdString(bookToEdit->getPublisher()));
        spinYear->setValue(bookToEdit->getYear());
        spinQuantity->setValue(bookToEdit->getQuantity());

        QString localCover = QCoreApplication::applicationDirPath() + "/data/covers/" + txtId->text() + ".jpg";
        if(QFile::exists(localCover)) {
            currentImagePath = localCover;
            QPixmap pixmap(localCover);
            lblImage->setPixmap(pixmap.scaled(lblImage->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
            btnRemoveImage->show();
        }
    }
}

void BookFormWidget::setupUI() {
    this->setStyleSheet("background-color: white; border-radius: 8px;");
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(25, 25, 25, 25);

    // --- HEADER ---
    QHBoxLayout *headerLayout = new QHBoxLayout();
    QLabel *lblHeader = new QLabel(isEditMode ? "Chỉnh Sửa Thông Tin Sách" : "Thêm Sách Mới Vào Thư Viện");
    lblHeader->setStyleSheet("font-size: 22px; font-weight: bold; color: #2c3e50; border: none;");
    
    btnCancel = new QPushButton("Quay lại (Dashboard)");
    btnCancel->setCursor(Qt::PointingHandCursor);
    btnCancel->setStyleSheet("background-color: #95a5a6; color: white; padding: 8px 16px; border-radius: 5px; font-weight: bold;");
    
    headerLayout->addWidget(lblHeader);
    headerLayout->addStretch();
    headerLayout->addWidget(btnCancel);

    mainLayout->addLayout(headerLayout);
    mainLayout->addSpacing(20);

    // --- SPLIT CONTENT ---
    QHBoxLayout *contentLayout = new QHBoxLayout();

    // CỘT TRÁI: KHUNG ẢNH
    QWidget *imageCard = new QWidget();
    imageCard->setStyleSheet("background-color: #f8f9fa; border: 1px solid #e0e0e0; border-radius: 8px;");
    QVBoxLayout *imageCardLayout = new QVBoxLayout(imageCard);
    imageCardLayout->setContentsMargins(15, 15, 15, 15);

    lblImage = new QLabel("Chưa có ảnh bìa\n\n(Hỗ trợ .jpg, .png)");
    lblImage->setFixedSize(220, 290);
    lblImage->setAlignment(Qt::AlignCenter);
    lblImage->setStyleSheet("border: 2px dashed #bdc3c7; border-radius: 6px; color: #7f8c8d; font-size: 13px; background-color: #ffffff;");

    btnUpload = new QPushButton("📷 Chọn ảnh bìa");
    btnUpload->setCursor(Qt::PointingHandCursor);
    btnUpload->setStyleSheet("background-color: #3498db; color: white; padding: 10px; border-radius: 5px; font-weight: bold; font-size: 13px;");

    btnRemoveImage = new QPushButton("🗑 Xóa ảnh bìa");
    btnRemoveImage->setCursor(Qt::PointingHandCursor);
    btnRemoveImage->setStyleSheet("background-color: #e74c3c; color: white; padding: 8px; border-radius: 5px; font-weight: bold; font-size: 12px;");
    btnRemoveImage->hide();

    imageCardLayout->addWidget(lblImage, 0, Qt::AlignCenter);
    imageCardLayout->addSpacing(15);
    imageCardLayout->addWidget(btnUpload);
    imageCardLayout->addWidget(btnRemoveImage);
    imageCardLayout->addStretch();

    // CỘT PHẢI: FORM
    QWidget *formCard = new QWidget();
    formCard->setStyleSheet("background-color: #f8f9fa; border: 1px solid #e0e0e0; border-radius: 8px;");
    QVBoxLayout *formCardLayout = new QVBoxLayout(formCard);
    formCardLayout->setContentsMargins(25, 25, 25, 25);

    QFormLayout *formLayout = new QFormLayout();
    formLayout->setSpacing(12);
    formLayout->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);

    QString labelStyle = "color: #2c3e50; font-weight: bold; font-size: 13px; border: none;";
    
    // FIX: Đổi padding dọc thành min-height cho style mặc định của QLineEdit và QSpinBox
    QString inputStyle = "QLineEdit, QSpinBox { padding: 0px 10px; min-height: 35px; border: 1px solid #ccc; border-radius: 5px; font-size: 13px; color: #2c3e50; background-color: white; }"
                         "QLineEdit:focus, QSpinBox:focus { border: 2px solid #3498db; }";

    txtId = new QLineEdit(); txtId->setStyleSheet(inputStyle); txtId->setPlaceholderText("VD: BK-001, CS101...");
    txtTitle = new QLineEdit(); txtTitle->setStyleSheet(inputStyle); txtTitle->setPlaceholderText("Nhập tên sách đầy đủ...");
    txtAuthor = new QLineEdit(); txtAuthor->setStyleSheet(inputStyle); txtAuthor->setPlaceholderText("Nhập tên tác giả...");
    txtCategory = new QLineEdit(); txtCategory->setStyleSheet(inputStyle); txtCategory->setPlaceholderText("VD: Công nghệ thông tin, Văn học...");
    txtPublisher = new QLineEdit(); txtPublisher->setStyleSheet(inputStyle); txtPublisher->setPlaceholderText("VD: NXB Giáo dục, NXB Trẻ...");

    spinYear = new QSpinBox();
    spinYear->setRange(1000, QDate::currentDate().year());
    spinYear->setValue(QDate::currentDate().year());
    spinYear->setStyleSheet(inputStyle);

    spinQuantity = new QSpinBox();
    spinQuantity->setRange(1, 10000);
    spinQuantity->setValue(1);
    spinQuantity->setStyleSheet(inputStyle);

    lblIdStatus = new QLabel();
    lblIdStatus->setStyleSheet("font-size: 12px; font-weight: bold; border: none; background: transparent;");
    lblIdStatus->hide();

    QVBoxLayout *idLayout = new QVBoxLayout();
    idLayout->addWidget(txtId);
    idLayout->addWidget(lblIdStatus);

    auto createLabel = [labelStyle](const QString &text) -> QLabel* {
        QLabel *lbl = new QLabel(text);
        lbl->setStyleSheet(labelStyle);
        return lbl;
    };

    formLayout->addRow(createLabel("Mã Sách:"), idLayout);
    formLayout->addRow(createLabel("Tên Sách:"), txtTitle);
    formLayout->addRow(createLabel("Tác Giả:"), txtAuthor);
    formLayout->addRow(createLabel("Thể Loại:"), txtCategory);
    formLayout->addRow(createLabel("Nhà Xuất Bản:"), txtPublisher);
    formLayout->addRow(createLabel("Năm Xuất Bản:"), spinYear);
    formLayout->addRow(createLabel("Số Lượng Kho:"), spinQuantity);

    // --- DÒNG CHỮ TRẠNG THÁI (Chỉ chữ, không viền, không nền) ---
    lblSubmitStatus = new QLabel();
    lblSubmitStatus->setAlignment(Qt::AlignCenter);
    lblSubmitStatus->hide();

    // --- NÚT BẤM ---
    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnSave = new QPushButton(isEditMode ? "Cập Nhật Thông Tin" : "Thêm Sách Vào Hệ Thống");
    btnSave->setCursor(Qt::PointingHandCursor);
    btnSave->setStyleSheet("background-color: #27ae60; color: white; padding: 12px 20px; border-radius: 5px; font-weight: bold; font-size: 14px;");

    QPushButton *btnReset = new QPushButton("Nhập Lại");
    btnReset->setCursor(Qt::PointingHandCursor);
    btnReset->setStyleSheet("background-color: #e67e22; color: white; padding: 12px 20px; border-radius: 5px; font-weight: bold; font-size: 14px;");

    btnLayout->addWidget(btnSave, 2);
    btnLayout->addWidget(btnReset, 1);

    formCardLayout->addLayout(formLayout);
    formCardLayout->addSpacing(10);
    formCardLayout->addWidget(lblSubmitStatus); // Nhét dòng chữ vào ngay trên nút bấm
    formCardLayout->addSpacing(10);
    formCardLayout->addLayout(btnLayout);

    contentLayout->addWidget(imageCard, 1);
    contentLayout->addSpacing(20);
    contentLayout->addWidget(formCard, 2);

    mainLayout->addLayout(contentLayout);

    // CONNECTS
    connect(btnUpload, &QPushButton::clicked, this, &BookFormWidget::onUploadImageClicked);
    connect(btnRemoveImage, &QPushButton::clicked, this, &BookFormWidget::onRemoveImageClicked);
    connect(btnSave, &QPushButton::clicked, this, &BookFormWidget::onSaveClicked);
    connect(btnCancel, &QPushButton::clicked, this, &BookFormWidget::onCancelClicked);
    connect(txtId, &QLineEdit::textChanged, this, &BookFormWidget::onIdTextChanged);
    connect(btnReset, &QPushButton::clicked, this, &BookFormWidget::resetForm);
    connect(txtTitle, &QLineEdit::textChanged, this, [this]() { lblSubmitStatus->hide(); });
}

void BookFormWidget::resetForm() {
    if (!isEditMode) {
        txtId->clear();
        txtTitle->clear();
        txtAuthor->clear();
        txtCategory->clear();
        txtPublisher->clear();
        spinYear->setValue(QDate::currentDate().year());
        spinQuantity->setValue(1);
        onRemoveImageClicked();
        lblIdStatus->hide();
    }
}

// Hàm chỉ in ra chữ, không nền, không viền
void BookFormWidget::setStatus(bool success, const QString& text) {
    lblSubmitStatus->setText(text);
    if (success) {
        // Chỉ hiện chữ màu xanh lá
        lblSubmitStatus->setStyleSheet("color: #27ae60; font-size: 15px; font-weight: bold; border: none; background: transparent;");
        resetForm(); // Xóa sạch dữ liệu để nhập sách mới
    } else {
        // Chỉ hiện chữ màu đỏ
        lblSubmitStatus->setStyleSheet("color: #e74c3c; font-size: 15px; font-weight: bold; border: none; background: transparent;");
    }
    lblSubmitStatus->show();
}

void BookFormWidget::setLibraryManager(LibraryManager* manager) {
    libraryManager = manager;
}

void BookFormWidget::onIdTextChanged(const QString &text) {
    lblSubmitStatus->hide();
    if (isEditMode || !libraryManager) return;

    QString trimmedId = text.trimmed();
    if (trimmedId.isEmpty()) {
        lblIdStatus->hide();
        // FIX: Bỏ padding dọc, dùng min-height: 35px
        txtId->setStyleSheet("QLineEdit { padding: 0px 10px; min-height: 35px; border: 1px solid #ccc; border-radius: 5px; font-size: 13px; color: #2c3e50; background-color: white; }");
        btnSave->setEnabled(true);
        btnSave->setStyleSheet("background-color: #27ae60; color: white; padding: 12px 20px; border-radius: 5px; font-weight: bold; font-size: 14px;");
        return;
    }

    bool exists = false;
    for (const auto& b : libraryManager->getBooks()) {
        if (QString::fromStdString(b.getId()).compare(trimmedId, Qt::CaseInsensitive) == 0) {
            exists = true;
            break;
        }
    }

    if (exists) {
        lblIdStatus->setText("Mã sách này đã tồn tại trong thư viện!");
        lblIdStatus->setStyleSheet("color: #e74c3c; font-size: 12px; font-weight: bold; border: none; background: transparent;");
        lblIdStatus->show();
        // FIX: Bỏ padding dọc, dùng min-height: 35px
        txtId->setStyleSheet("QLineEdit { padding: 0px 10px; min-height: 35px; border: 2px solid #e74c3c; border-radius: 5px; font-size: 13px; color: #2c3e50; background-color: #fadbd8; }");
        btnSave->setEnabled(false);
        btnSave->setStyleSheet("background-color: #95a5a6; color: white; padding: 12px 20px; border-radius: 5px; font-weight: bold; font-size: 14px;");
    } else {
        lblIdStatus->setText("Mã sách hợp lệ");
        lblIdStatus->setStyleSheet("color: #27ae60; font-size: 12px; font-weight: bold; border: none; background: transparent;");
        lblIdStatus->show();
        // FIX: Bỏ padding dọc, dùng min-height: 35px
        txtId->setStyleSheet("QLineEdit { padding: 0px 10px; min-height: 35px; border: 2px solid #27ae60; border-radius: 5px; font-size: 13px; color: #2c3e50; background-color: #e8f8f5; }");
        btnSave->setEnabled(true);
        btnSave->setStyleSheet("background-color: #27ae60; color: white; padding: 12px 20px; border-radius: 5px; font-weight: bold; font-size: 14px;");
    }
}

void BookFormWidget::onUploadImageClicked() {
    QString imagePath = QFileDialog::getOpenFileName(this, "Chọn ảnh bìa sách", "", "Images (*.png *.jpg *.jpeg)");
    if (!imagePath.isEmpty()) {
        currentImagePath = imagePath;
        QPixmap pixmap(imagePath);
        lblImage->setPixmap(pixmap.scaled(lblImage->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        lblImage->setStyleSheet("border: 1px solid #27ae60; border-radius: 6px; background-color: #ffffff;");
        btnRemoveImage->show();
    }
}

void BookFormWidget::onRemoveImageClicked() {
    currentImagePath = "";
    lblImage->clear();
    lblImage->setText("Chưa có ảnh bìa\n\n(Hỗ trợ .jpg, .png)");
    lblImage->setStyleSheet("border: 2px dashed #bdc3c7; border-radius: 6px; color: #7f8c8d; font-size: 13px; background-color: #ffffff;");
    btnRemoveImage->hide();
}

Book BookFormWidget::getBookData() const {
    return Book(
        txtId->text().trimmed().toStdString(),
        txtTitle->text().trimmed().toStdString(),
        txtAuthor->text().trimmed().toStdString(),
        txtCategory->text().trimmed().toStdString(),
        txtPublisher->text().trimmed().toStdString(),
        spinYear->value(),
        spinQuantity->value()
    );
}

void BookFormWidget::onSaveClicked() {
    if (txtId->text().trimmed().isEmpty() || txtTitle->text().trimmed().isEmpty()) {
        setStatus(false, "Thêm sách thất bại: Vui lòng nhập đủ Mã sách và Tên sách!");
        return;
    }

    if (!currentImagePath.isEmpty() && !currentImagePath.contains("/data/covers/")) {
        QString coversPath = QCoreApplication::applicationDirPath() + "/data/covers";
        QDir().mkpath(coversPath);
        
        QString newImagePath = coversPath + "/" + txtId->text().trimmed() + ".jpg";
        if (QFile::exists(newImagePath)) QFile::remove(newImagePath);
        QFile::copy(currentImagePath, newImagePath);
    }

    emit saveRequested(getBookData());
}

void BookFormWidget::onCancelClicked() {
    emit formClosed();
}