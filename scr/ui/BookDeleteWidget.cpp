#include "ui/BookDeleteWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

BookDeleteWidget::BookDeleteWidget(LibraryManager& manager, QWidget *parent)
    : QWidget(parent), quanLyThuVien(manager) {
    setupUI();
    clearCard();
}

void BookDeleteWidget::setupUI() {
    this->setStyleSheet("background-color: white; border-radius: 8px;");
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(30, 30, 30, 30);

    QHBoxLayout *headerLayout = new QHBoxLayout();
    QLabel *lblTitle = new QLabel("Hủy Bỏ Sách Khỏi Hệ Thống");
    lblTitle->setStyleSheet("font-size: 22px; font-weight: bold; color: #e74c3c; border: none;");

    btnClose = new QPushButton("Quay lại (Dashboard)");
    btnClose->setCursor(Qt::PointingHandCursor);
    btnClose->setStyleSheet("background-color: #95a5a6; color: white; padding: 6px 12px; border-radius: 4px; font-weight: bold;");

    headerLayout->addWidget(lblTitle);
    headerLayout->addStretch();
    headerLayout->addWidget(btnClose);

    QHBoxLayout *searchLayout = new QHBoxLayout();
    txtSearchId = new QLineEdit();
    txtSearchId->setPlaceholderText("Nhập chính xác Mã sách cần xóa...");

    txtSearchId->setStyleSheet("padding: 10px; border: 1px solid #bdc3c7; border-radius: 5px; font-size: 14px; color: #2c3e50; background-color: white;");

    btnSearch = new QPushButton("🔍 Tìm Cuốn Sách Này");
    btnSearch->setCursor(Qt::PointingHandCursor);
    btnSearch->setStyleSheet("background-color: #34495e; color: white; padding: 10px 20px; border-radius: 5px; font-weight: bold; font-size: 14px;");

    searchLayout->addWidget(txtSearchId, 1);
    searchLayout->addWidget(btnSearch);

    lblStatus = new QLabel("");
    lblStatus->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    lblStatus->hide();

    cardWidget = new QWidget();
    cardWidget->setStyleSheet("background-color: #fef9f9; border: 1px solid #f5c6cb; border-radius: 8px;");
    QVBoxLayout *cardLayout = new QVBoxLayout(cardWidget);
    cardLayout->setContentsMargins(20, 20, 20, 20);

    lblBookTitle = new QLabel("");
    lblBookTitle->setStyleSheet("font-size: 18px; font-weight: bold; color: #c0392b; border: none;");
    lblBookTitle->setWordWrap(true);

    lblBookDetails = new QLabel("");
    lblBookDetails->setStyleSheet("font-size: 14px; color: #34495e; border: none; line-height: 1.5;");
    lblBookDetails->setWordWrap(true);

    cardLayout->addWidget(lblBookTitle);
    cardLayout->addWidget(lblBookDetails);

    btnDelete = new QPushButton("🗑 XÁC NHẬN XÓA VĨNH VIỄN");
    btnDelete->setCursor(Qt::PointingHandCursor);
    btnDelete->setStyleSheet("background-color: #e74c3c; color: white; padding: 12px; border-radius: 5px; font-weight: bold; font-size: 15px;");
    btnDelete->setFixedHeight(45);

    mainLayout->addLayout(headerLayout);
    mainLayout->addSpacing(20);
    mainLayout->addLayout(searchLayout);
    mainLayout->addSpacing(10);
    mainLayout->addWidget(lblStatus);
    mainLayout->addSpacing(10);
    mainLayout->addWidget(cardWidget);
    mainLayout->addSpacing(15);
    mainLayout->addWidget(btnDelete);
    mainLayout->addStretch();

    connect(btnSearch, &QPushButton::clicked, this, &BookDeleteWidget::onSearchClicked);
    connect(txtSearchId, &QLineEdit::returnPressed, this, &BookDeleteWidget::onSearchClicked);
    connect(txtSearchId, &QLineEdit::textChanged, this, &BookDeleteWidget::onSearchClicked);
    connect(btnDelete, &QPushButton::clicked, this, &BookDeleteWidget::onDeleteClicked);
    connect(btnClose, &QPushButton::clicked, this, &BookDeleteWidget::onCloseClicked);
}

void BookDeleteWidget::clearCard() {
    currentBookId = "";
    cardWidget->hide();
    btnDelete->hide();
}

void BookDeleteWidget::onSearchClicked() {
    lblStatus->hide();
    QString targetId = txtSearchId->text().trimmed();

    if (targetId.isEmpty()) {
        clearCard();
        return;
    }

    auto allBooks = quanLyThuVien.getBooks();
    bool found = false;

    for (const auto& b : allBooks) {
        if (Helpers::containsNormalized(b.getId(), targetId.toStdString()) ||
            Helpers::containsNormalized(b.getTitle(), targetId.toStdString()) ||
            Helpers::containsNormalized(b.getAuthor(), targetId.toStdString())) {

            currentBookId = QString::fromStdString(b.getId());

            lblBookTitle->setText("📖 Tên sách: " + QString::fromStdString(b.getTitle()) + " [" + currentBookId + "]");
            QString details = QString("Tác giả: %1\nThể loại: %2\nNhà Xuất Bản: %3\nNăm Xuất Bản: %4\nSố lượng trong kho: %5 cuốn")
                              .arg(QString::fromStdString(b.getAuthor()))
                              .arg(QString::fromStdString(b.getCategory()))
                              .arg(QString::fromStdString(b.getPublisher()))
                              .arg(b.getYear())
                              .arg(b.getQuantity());
            lblBookDetails->setText(details);

            cardWidget->show();
            btnDelete->show();
            found = true;
            break;
        }
    }

    if (!found) {
        clearCard();
        lblStatus->setText("Không tìm thấy sách nào khớp với từ khóa: '" + targetId + "'.");
        lblStatus->setStyleSheet("color: #e74c3c; font-size: 14px; font-weight: bold; border: none;");
        lblStatus->show();
    }
}

void BookDeleteWidget::onDeleteClicked() {
    if (currentBookId.isEmpty()) return;

    auto allBooks = quanLyThuVien.getBooks();
    Book bookToDelete;
    for(const auto& b : allBooks) {
        if(QString::fromStdString(b.getId()) == currentBookId) {
            bookToDelete = b; break;
        }
    }

    if (bookToDelete.getAvailable() < bookToDelete.getQuantity()) {
        lblStatus->setText("Xóa thất bại: Sách đang được mượn, yêu cầu độc giả trả sách trước!");
        lblStatus->setStyleSheet("color: #e74c3c; font-size: 14px; font-weight: bold; border: none;");
        lblStatus->show();
        return;
    }

    if (quanLyThuVien.removeBook(currentBookId.toStdString())) {
        txtSearchId->clear();
        clearCard();

        lblStatus->setText("Xóa sách thành công!");
        lblStatus->setStyleSheet("color: #27ae60; font-size: 15px; font-weight: bold; border: none;");
        lblStatus->show();
    } else {
        lblStatus->setText("Xóa thất bại: Lỗi hệ thống!");
        lblStatus->setStyleSheet("color: #e74c3c; font-size: 15px; font-weight: bold; border: none;");
        lblStatus->show();
    }
}

void BookDeleteWidget::onCloseClicked() {
    emit formClosed();
}