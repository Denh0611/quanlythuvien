#ifndef THANHTIMKIEMH
#define THANHTIMKIEMH

#include <QLineEdit>

class ThanhTimKiem : public QLineEdit {
    Q_OBJECT
public:
    explicit ThanhTimKiem(QWidget* cha = nullptr);
};

#endif