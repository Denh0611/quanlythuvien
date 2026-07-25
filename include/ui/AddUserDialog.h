#ifndef ADDUSERDIALOG_H
#define ADDUSERDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include "library/LibraryManager.h"

class AddUserDialog : public QDialog {
    Q_OBJECT
public:
    explicit AddUserDialog(LibraryManager& manager, QWidget* parent = nullptr);

private slots:
    void onSave();

private:
    LibraryManager& manager;
    QLineEdit* usernameEdit;
    QLineEdit* passwordEdit;
    QComboBox* roleCombo;
    QPushButton* saveBtn;
    QLabel* errorLabel;
};

#endif // ADDUSERDIALOG_H