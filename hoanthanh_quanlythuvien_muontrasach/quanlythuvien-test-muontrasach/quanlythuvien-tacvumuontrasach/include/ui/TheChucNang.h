#ifndef THECHUCNANGH
#define THECHUCNANGH

#include <QPushButton>
#include <QString>

class TheChucNang : public QPushButton {
    Q_OBJECT
public:
    explicit TheChucNang(const QString& bieuTuong, const QString& tenChucNang, QWidget* cha = nullptr);
};

#endif