#include "ui/TheChucNang.h"

TheChucNang::TheChucNang(const QString& bieuTuong, const QString& tenChucNang, QWidget* cha)
    : QPushButton(bieuTuong + "   " + tenChucNang, cha) {

    setStyleSheet(
        "TheChucNang {"
        "   background-color: #FFFFFF;"
        "   border: 1px solid #D1D5DB;"
        "   border-radius: 8px;"
        "   color: #1F2937;"
        "   font-size: 15px;"
        "   font-weight: bold;"
        "   text-align: left;"
        "   padding-left: 20px;"
        "}"
        "TheChucNang:hover {"
        "   border-color: #2E7D32;"
        "   background-color: #E8F5E9;"
        "}"
        "TheChucNang:pressed {"
        "   background-color: #81C784;"
        "}"
        "TheChucNang:focus {"
        "   outline: none;"
        "   border: 2px solid #81C784;"
        "}"
    );

    setMinimumSize(250, 80);
    setCursor(Qt::PointingHandCursor);
}