#include "ui/BookSearchWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QDialog>
#include <QPixmap>
#include <QFile>
#include <QCoreApplication>
#include <QBrush>
#include <QColor>

BookSearchWidget::BookSearchWidget(LibraryManager& manager, QWidget *parent)
    : QWidget(parent), quanLyThuVien(manager) {
    setupUI();
    loadData();
    quanLyThuVien.attach(this);
}

BookSearchWidget::~BookSearchWidget() {
    quanLyThuVien.detach(this);
}

// Goi tu dong boi LibraryManager::notifyObservers() sau moi thay doi du lieu
void BookSearchWidget::update() {
    loadData(txtSearch ? txtSearch->text().trimmed() : QString());
}

void BookSearchWidget::setupUI() {
    this->setStyleSheet("background-color: white; border-radius: 8px;");
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    // --- Header ---
    QHBoxLayout *headerLayout = new QHBoxLayout();
    QLabel *lblTitle = new QLabel("Tra Cứu & Danh Sách Thư Viện");
    lblTitle->setStyleSheet("font-size: 22px; font-weight: bold; color: #2c3e50; border: none;");
    btnClose = new QPushButton("Quay lại (Dashboard)");
    btnClose->setCursor(Qt::PointingHandCursor);
    btnClose->setStyleSheet("background-color: #95a5a6; color: white; padding: 6px 12px; border-radius: 4px; font-weight: bold;");
    headerLayout->addWidget(lblTitle);
    headerLayout->addStretch();
    headerLayout->addWidget(btnClose);

    // --- Khung tìm kiếm ---
    QHBoxLayout *searchLayout = new QHBoxLayout();
    txtSearch = new QLineEdit();
    txtSearch->setPlaceholderText("Nhập mã, tên sách hoặc tác giả để tìm kiếm...");
    txtSearch->setStyleSheet("padding: 10px; border: 1px solid #bdc3c7; border-radius: 5px; font-size: 14px; color: #2c3e50; background-color: white;");
    
    btnSearch = new QPushButton("🔍 Tìm Kiếm");
    btnSearch->setCursor(Qt::PointingHandCursor);
    btnSearch->setStyleSheet("background-color: #3498db; color: white; padding: 10px 20px; border-radius: 5px; font-weight: bold; font-size: 14px;");
    
    btnShowAll = new QPushButton("🔄 Làm Mới / Tất Cả");
    btnShowAll->setCursor(Qt::PointingHandCursor);
    btnShowAll->setStyleSheet("background-color: #e67e22; color: white; padding: 10px 20px; border-radius: 5px; font-weight: bold; font-size: 14px;");

    searchLayout->addWidget(txtSearch, 1); 
    searchLayout->addWidget(btnSearch);
    searchLayout->addWidget(btnShowAll);

    // --- Dòng thông báo Inline ---
    lblMessage = new QLabel();
    lblMessage->setStyleSheet("color: #e74c3c; font-size: 14px; font-weight: bold; padding: 4px 0px;");
    lblMessage->hide(); 

    // --- Bảng kết quả ---
    tableResults = new QTableWidget();
    tableResults->setColumnCount(6);
    tableResults->setHorizontalHeaderLabels({"Mã Sách", "Tên Sách", "Tác Giả", "Thể Loại", "Nhà XB", "Còn Lại / Tổng"});
    tableResults->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableResults->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableResults->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableResults->setAlternatingRowColors(true);
    tableResults->setShowGrid(false);

    tableResults->setStyleSheet(
        "QTableWidget {"
        "   background-color: white;"
        "   alternate-background-color: #f8f9fa;"
        "   color: #2c3e50;"
        "   border: 1px solid #ecf0f1;"
        "   border-radius: 5px;"
        "   font-size: 13px;"
        "}"
        "QHeaderView::section {"
        "   background-color: #2c3e50;"
        "   color: white;"
        "   padding: 8px;"
        "   font-weight: bold;"
        "   border: none;"
        "}"
        "QTableWidget::item:selected {"
        "   background-color: #3498db;"
        "   color: white;"
        "}"
    );

    mainLayout->addLayout(headerLayout);
    mainLayout->addSpacing(15);
    mainLayout->addLayout(searchLayout);
    mainLayout->addWidget(lblMessage);
    mainLayout->addSpacing(5);
    mainLayout->addWidget(tableResults);

    // KẾT NỐI TÍN HIỆU
    connect(btnSearch, &QPushButton::clicked, this, &BookSearchWidget::onSearchClicked);
    connect(btnShowAll, &QPushButton::clicked, this, &BookSearchWidget::onShowAllClicked);
    connect(txtSearch, &QLineEdit::returnPressed, this, &BookSearchWidget::onSearchClicked);
    connect(btnClose, &QPushButton::clicked, this, &BookSearchWidget::onCloseClicked);
    
    // Tín hiệu nhấp đúp chuột vào hàng để mở ảnh bìa
    connect(tableResults, &QTableWidget::cellDoubleClicked, this, &BookSearchWidget::onBookDoubleClicked);
}

void BookSearchWidget::loadData(const QString& keyword) {
    tableResults->setRowCount(0); 
    auto allBooks = quanLyThuVien.getBooks();
    int row = 0;
    for (const auto& book : allBooks) {
        QString id = QString::fromStdString(book.getId());
        QString title = QString::fromStdString(book.getTitle());
        QString author = QString::fromStdString(book.getAuthor());

        if (keyword.isEmpty() || id.contains(keyword, Qt::CaseInsensitive) || 
            title.contains(keyword, Qt::CaseInsensitive) || author.contains(keyword, Qt::CaseInsensitive)) {
            
            tableResults->insertRow(row);
            tableResults->setItem(row, 0, new QTableWidgetItem(id));
            tableResults->setItem(row, 1, new QTableWidgetItem(title));
            tableResults->setItem(row, 2, new QTableWidgetItem(author));
            tableResults->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(book.getCategory())));
            tableResults->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(book.getPublisher())));
            
            // Hien thi "Con lai/Tong" (vd: 3/5) thay vi chi Tong co dinh,
            // de phan anh dung so sach thuc te con trong kho sau moi lan muon/tra.
            QString soLuongText = QString::number(book.getAvailable()) + " / " + QString::number(book.getQuantity());
            QTableWidgetItem *qtyItem = new QTableWidgetItem(soLuongText);
            qtyItem->setTextAlignment(Qt::AlignCenter);
            if (book.getAvailable() <= 0) {
                qtyItem->setForeground(QBrush(QColor("#e74c3c"))); // het sach -> do
            }
            tableResults->setItem(row, 5, qtyItem);
            row++;
        }
    }
}

void BookSearchWidget::onSearchClicked() {
    QString tuKhoa = txtSearch->text().trimmed();
    loadData(tuKhoa);

    if (!tuKhoa.isEmpty() && tableResults->rowCount() == 0) {
        lblMessage->setText("❌ Không tìm thấy cuốn sách nào khớp với từ khóa: '" + tuKhoa + "'");
        lblMessage->show();
    } else {
        lblMessage->hide();
    }
}

void BookSearchWidget::onShowAllClicked() {
    txtSearch->clear();
    lblMessage->hide(); 
    loadData("");
}

// LOGIC XEM ẢNH BÌA DẠNG LIGHTBOX
void BookSearchWidget::onBookDoubleClicked(int row, int /*column*/) {
    QString bookId = tableResults->item(row, 0)->text();
    QString bookTitle = tableResults->item(row, 1)->text();

    // Tạo cửa sổ Custom (Không dùng QMessageBox)
    QDialog *previewDialog = new QDialog(this);
    previewDialog->setWindowTitle("Xem Ảnh Bìa");
    previewDialog->setFixedSize(360, 520);
    previewDialog->setStyleSheet("background-color: white; border-radius: 8px;");
    // Xóa nút hỏi chấm (?) trên thanh tiêu đề của Windows cho gọn
    previewDialog->setWindowFlags(previewDialog->windowFlags() & ~Qt::WindowContextHelpButtonHint);

    QVBoxLayout *layout = new QVBoxLayout(previewDialog);
    layout->setContentsMargins(20, 20, 20, 20);

    QLabel *lblTitle = new QLabel(bookTitle);
    lblTitle->setStyleSheet("font-size: 16px; font-weight: bold; color: #2c3e50; border: none;");
    lblTitle->setAlignment(Qt::AlignCenter);
    lblTitle->setWordWrap(true);

    QLabel *lblImage = new QLabel();
    lblImage->setAlignment(Qt::AlignCenter);
    lblImage->setFixedSize(320, 420);

    QString imagePath = QCoreApplication::applicationDirPath() + "/data/covers/" + bookId + ".jpg";
    if (QFile::exists(imagePath)) {
        QPixmap pixmap(imagePath);
        lblImage->setPixmap(pixmap.scaled(lblImage->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        lblImage->setStyleSheet("border: 1px solid #ecf0f1; border-radius: 6px;");
    } else {
        lblImage->setText("Chưa có ảnh bìa");
        lblImage->setStyleSheet("color: #7f8c8d; font-size: 14px; font-style: italic; border: 2px dashed #bdc3c7; border-radius: 6px;");
    }

    QPushButton *btnClose = new QPushButton("Đóng");
    btnClose->setCursor(Qt::PointingHandCursor);
    btnClose->setStyleSheet("background-color: #e74c3c; color: white; padding: 8px; border-radius: 4px; font-weight: bold;");
    connect(btnClose, &QPushButton::clicked, previewDialog, &QDialog::accept);

    layout->addWidget(lblTitle);
    layout->addSpacing(10);
    layout->addWidget(lblImage);
    layout->addSpacing(10);
    layout->addWidget(btnClose);

    previewDialog->exec();
}

void BookSearchWidget::onCloseClicked() {
    emit formClosed();
}