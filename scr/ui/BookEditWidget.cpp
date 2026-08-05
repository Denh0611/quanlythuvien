#include "ui/BookEditWidget.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QHeaderView>
#include <QDateTime>

BookEditWidget::BookEditWidget(LibraryManager& manager, QWidget *parent)
    : QWidget(parent), quanLyThuVien(manager) {
    setupUI();
    loadTableData(); 
    clearForm(); 
}

void BookEditWidget::setupUI() {
    this->setStyleSheet("background-color: white; border-radius: 8px;");
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    // --- Header ---
    QHBoxLayout *headerLayout = new QHBoxLayout();
    QLabel *lblTitle = new QLabel("Chỉnh Sửa Dữ Liệu Sách");
    lblTitle->setStyleSheet("font-size: 22px; font-weight: bold; color: #d35400; border: none;");
    btnClose = new QPushButton("Quay lại (Dashboard)");
    btnClose->setCursor(Qt::PointingHandCursor);
    btnClose->setStyleSheet("background-color: #95a5a6; color: white; padding: 6px 12px; border-radius: 4px; font-weight: bold;");
    headerLayout->addWidget(lblTitle);
    headerLayout->addStretch();
    headerLayout->addWidget(btnClose);

    // --- Split Layout ---
    QHBoxLayout *splitLayout = new QHBoxLayout();

    // =============== BÊN TRÁI: LIVE SEARCH & BẢNG ===============
    QVBoxLayout *leftLayout = new QVBoxLayout();
    txtLiveSearch = new QLineEdit();
    txtLiveSearch->setPlaceholderText("Gõ từ khóa để lọc sách tức thì...");
    // SỬA LỖI MÀU CHỮ: Ép chữ đen (#2c3e50), nền trắng
    txtLiveSearch->setStyleSheet("padding: 8px; border: 1px solid #3498db; border-radius: 4px; font-size: 13px; color: #2c3e50; background-color: white;");

    tableBooks = new QTableWidget();
    tableBooks->setColumnCount(3);
    tableBooks->setHorizontalHeaderLabels({"Mã", "Tên Sách", "Tác Giả"});
    tableBooks->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    tableBooks->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableBooks->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableBooks->setSelectionMode(QAbstractItemView::SingleSelection);
    tableBooks->setAlternatingRowColors(true);
    // SỬA LỖI MÀU CHỮ BẢNG: Ép chữ màu đen cho toàn bộ QTableWidget
    tableBooks->setStyleSheet(
        "QTableWidget { background-color: white; color: #2c3e50; border: 1px solid #bdc3c7; border-radius: 4px; font-size: 13px; }"
        "QHeaderView::section { background-color: #34495e; color: white; font-weight: bold; border: none; padding: 4px; }"
        "QTableWidget::item:selected { background-color: #f39c12; color: white; }"
    );

    leftLayout->addWidget(txtLiveSearch);
    leftLayout->addWidget(tableBooks);

    // =============== BÊN PHẢI: FORM CHỈNH SỬA ===============
    formContainer = new QWidget();
    formContainer->setStyleSheet("background-color: #f8f9fa; border: 1px solid #e0e0e0; border-radius: 8px;");
    QVBoxLayout *rightLayout = new QVBoxLayout(formContainer);
    
    QFormLayout *formLayout = new QFormLayout();
    
    // SỬA LỖI MÀU CHỮ INPUT CÁC Ô NHẬP LIỆU:
    QString inputStyle = "QLineEdit, QSpinBox { padding: 6px; border: 1px solid #ccc; border-radius: 4px; background-color: white; color: #2c3e50; }";
    
    txtId = new QLineEdit();
    txtId->setReadOnly(true); 
    txtId->setStyleSheet("padding: 6px; border: 1px solid #ccc; border-radius: 4px; background-color: #ecf0f1; color: #7f8c8d; font-weight: bold;");
    
    txtTitle = new QLineEdit(); txtTitle->setStyleSheet(inputStyle);
    txtAuthor = new QLineEdit(); txtAuthor->setStyleSheet(inputStyle);
    txtCategory = new QLineEdit(); txtCategory->setStyleSheet(inputStyle);
    txtPublisher = new QLineEdit(); txtPublisher->setStyleSheet(inputStyle);
    
    spinYear = new QSpinBox(); 
    spinYear->setRange(1000, QDate::currentDate().year());
    spinYear->setStyleSheet(inputStyle);
    
    spinQuantity = new QSpinBox();
    spinQuantity->setRange(1, 10000);
    spinQuantity->setStyleSheet(inputStyle);

    // SỬA LỖI MÀU CHỮ LABEL: Hàm sinh Label chuẩn màu đen
    auto createLabel = [](const QString& text) {
        QLabel* lbl = new QLabel(text);
        lbl->setStyleSheet("color: #2c3e50; font-weight: bold; border: none;");
        return lbl;
    };

    formLayout->addRow(createLabel("Mã Sách (Cố định):"), txtId);
    formLayout->addRow(createLabel("Tên Sách:"), txtTitle);
    formLayout->addRow(createLabel("Tác Giả:"), txtAuthor);
    formLayout->addRow(createLabel("Thể Loại:"), txtCategory);
    formLayout->addRow(createLabel("Nhà XB:"), txtPublisher);
    formLayout->addRow(createLabel("Năm XB:"), spinYear);
    formLayout->addRow(createLabel("Số Lượng:"), spinQuantity);

    // --- DÒNG CHỮ TRẠNG THÁI (KHÔNG POP-UP) ---
    lblSubmitStatus = new QLabel();
    lblSubmitStatus->setAlignment(Qt::AlignCenter);
    lblSubmitStatus->hide();

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnSave = new QPushButton("Cập Nhật Hệ Thống");
    btnSave->setCursor(Qt::PointingHandCursor);
    btnSave->setStyleSheet("background-color: #27ae60; color: white; padding: 10px; border-radius: 4px; font-weight: bold;");
    
    btnRevert = new QPushButton("Hoàn Tác Mặc Định");
    btnRevert->setCursor(Qt::PointingHandCursor);
    btnRevert->setStyleSheet("background-color: #e67e22; color: white; padding: 10px; border-radius: 4px; font-weight: bold;");

    btnLayout->addWidget(btnSave);
    btnLayout->addWidget(btnRevert);

    rightLayout->addLayout(formLayout);
    rightLayout->addStretch();
    rightLayout->addWidget(lblSubmitStatus); // Nhét vào trên nút bấm
    rightLayout->addSpacing(10);
    rightLayout->addLayout(btnLayout);

    splitLayout->addLayout(leftLayout, 1);
    splitLayout->addWidget(formContainer, 1);

    mainLayout->addLayout(headerLayout);
    mainLayout->addSpacing(10);
    mainLayout->addLayout(splitLayout, 1);

    connect(txtLiveSearch, &QLineEdit::textChanged, this, &BookEditWidget::onSearchTextChanged);
    connect(tableBooks, &QTableWidget::cellClicked, this, &BookEditWidget::onBookSelected);
    connect(btnSave, &QPushButton::clicked, this, &BookEditWidget::onSaveClicked);
    connect(btnRevert, &QPushButton::clicked, this, &BookEditWidget::onRevertClicked);
    connect(btnClose, &QPushButton::clicked, this, &BookEditWidget::onCloseClicked);
    
    // Tự động ẩn trạng thái khi người dùng sửa lỗi
    connect(txtTitle, &QLineEdit::textChanged, this, [this](){ lblSubmitStatus->hide(); });
}

void BookEditWidget::loadTableData(const QString& keyword) {
    tableBooks->setRowCount(0);
    auto allBooks = quanLyThuVien.getBooks();
    int row = 0;
    for (const auto& book : allBooks) {
        QString id = QString::fromStdString(book.getId());
        QString title = QString::fromStdString(book.getTitle());
        QString author = QString::fromStdString(book.getAuthor());

        if (keyword.isEmpty() || id.contains(keyword, Qt::CaseInsensitive) || 
            title.contains(keyword, Qt::CaseInsensitive) || author.contains(keyword, Qt::CaseInsensitive)) {
            
            tableBooks->insertRow(row);
            tableBooks->setItem(row, 0, new QTableWidgetItem(id));
            tableBooks->setItem(row, 1, new QTableWidgetItem(title));
            tableBooks->setItem(row, 2, new QTableWidgetItem(author));
            row++;
        }
    }
}

void BookEditWidget::onSearchTextChanged(const QString &text) {
    loadTableData(text.trimmed());
}

void BookEditWidget::onBookSelected(int row, int /*column*/) {
    lblSubmitStatus->hide();
    QString selectedId = tableBooks->item(row, 0)->text();
    auto allBooks = quanLyThuVien.getBooks();
    
    for (const auto& b : allBooks) {
        if (QString::fromStdString(b.getId()) == selectedId) {
            loadForm(b);
            break;
        }
    }
}

void BookEditWidget::loadForm(const Book& book) {
    currentBook = book; 
    txtId->setText(QString::fromStdString(book.getId()));
    txtTitle->setText(QString::fromStdString(book.getTitle()));
    txtAuthor->setText(QString::fromStdString(book.getAuthor()));
    txtCategory->setText(QString::fromStdString(book.getCategory()));
    txtPublisher->setText(QString::fromStdString(book.getPublisher()));
    spinYear->setValue(book.getYear());
    spinQuantity->setValue(book.getQuantity());

    formContainer->setEnabled(true); 
}

void BookEditWidget::clearForm() {
    txtId->clear();
    txtTitle->clear();
    txtAuthor->clear();
    txtCategory->clear();
    txtPublisher->clear();
    spinYear->setValue(2026);
    spinQuantity->setValue(1);
    lblSubmitStatus->hide();
    formContainer->setEnabled(false); 
}

void BookEditWidget::setStatus(bool success, const QString& text) {
    lblSubmitStatus->setText(text);
    if (success) {
        lblSubmitStatus->setStyleSheet("color: #27ae60; font-size: 15px; font-weight: bold; border: none; background: transparent;");
    } else {
        lblSubmitStatus->setStyleSheet("color: #e74c3c; font-size: 15px; font-weight: bold; border: none; background: transparent;");
    }
    lblSubmitStatus->show();
}

void BookEditWidget::onRevertClicked() {
    if (!txtId->text().isEmpty()) {
        loadForm(currentBook); 
        lblSubmitStatus->hide();
    }
}

void BookEditWidget::onSaveClicked() {
    if (txtId->text().trimmed().isEmpty() || txtTitle->text().trimmed().isEmpty()) {
        setStatus(false, "Cập nhật thất bại: Tên sách không được để trống!");
        return;
    }

    Book updatedBook(
        txtId->text().toStdString(),
        txtTitle->text().toStdString(),
        txtAuthor->text().toStdString(),
        txtCategory->text().toStdString(),
        txtPublisher->text().toStdString(),
        spinYear->value(),
        spinQuantity->value()
    );

    // BUG DA FIX: truoc day khong kiem tra ket qua updateBook(), nen khi cap
    // nhat that bai (vd: giam So Luong xuong thap hon so ban dang duoc muon)
    // giao dien van bao "thanh cong" trong khi du lieu khong duoc luu/hoac
    // (truoc khi fix LibraryManager::updateBook) bi sai lech "available".
    bool ok = quanLyThuVien.updateBook(txtId->text().toStdString(), updatedBook);
    if (ok) {
        setStatus(true, "Cập nhật thông tin sách thành công!");
    } else {
        setStatus(false, "Cập nhật thất bại: Số lượng mới không được nhỏ hơn số bản đang được mượn!");
    }
    
    // Refresh lại bảng bên trái để hiện tên mới ngay lập tức
    loadTableData(txtLiveSearch->text());
}

void BookEditWidget::onCloseClicked() {
    emit formClosed();
}