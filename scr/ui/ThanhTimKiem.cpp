#include "ui/ThanhTimKiem.h"
#include <QAction>

ThanhTimKiem::ThanhTimKiem(QWidget* cha) : QLineEdit(cha) {
    setPlaceholderText("Tìm kiếm chức năng...");
    setMinimumHeight(40);
    setMaximumWidth(400);

    setStyleSheet(
        "ThanhTimKiem {"
        "   background-color: #FFFFFF;"
        "   border: 1px solid #D1D5DB;"
        "   border-radius: 20px;"
        "   padding: 5px 15px 5px 35px;"
        "   color: #1F2937;"
        "   font-size: 14px;"
        "}"
        "ThanhTimKiem:focus {"
        "   border-color: #2E7D32;"
        "}"
    );

    QAction* hanhDongTimKiem = new QAction("🔍", this);
    addAction(hanhDongTimKiem, QLineEdit::LeadingPosition);
}