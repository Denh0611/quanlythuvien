#include "ui/AddUserDialog.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QMessageBox>

AddUserDialog::AddUserDialog(LibraryManager& manager, QWidget* parent)
    : QDialog(parent), manager(manager)
{
    setWindowTitle("Thêm tài khoản mới");
    setFixedSize(350, 220);
    setStyleSheet("QDialog { background: #F8FAF8; }");

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(12);

    QFormLayout* form = new QFormLayout;
    usernameEdit = new QLineEdit;
    usernameEdit->setPlaceholderText("Tên đăng nhập");
    passwordEdit = new QLineEdit;
    passwordEdit->setPlaceholderText("Mật khẩu");
    passwordEdit->setEchoMode(QLineEdit::Password);

    roleCombo = new QComboBox;
    roleCombo->addItem("Thủ thư (Librarian)", "librarian");
    roleCombo->addItem("Quản trị viên (Admin)", "admin");

    form->addRow("Username:", usernameEdit);
    form->addRow("Password:", passwordEdit);
    form->addRow("Vai trò:", roleCombo);

    errorLabel = new QLabel;
    errorLabel->setStyleSheet("color: #DC2626; font-size: 12px;");
    errorLabel->hide();

    saveBtn = new QPushButton("Lưu");
    saveBtn->setStyleSheet(
        "QPushButton {"
        "   background: #2E7D32; color: white; border: none; border-radius: 6px; padding: 8px 24px;"
        "}"
        "QPushButton:hover { background: #1B5E20; }"
    );
    connect(saveBtn, &QPushButton::clicked, this, &AddUserDialog::onSave);

    QHBoxLayout* btnLayout = new QHBoxLayout;
    btnLayout->addStretch();
    btnLayout->addWidget(saveBtn);

    mainLayout->addLayout(form);
    mainLayout->addWidget(errorLabel);
    mainLayout->addLayout(btnLayout);
}

void AddUserDialog::onSave() {
    QString username = usernameEdit->text().trimmed();
    QString password = passwordEdit->text().trimmed();
    QString role = roleCombo->currentData().toString();

    if (username.isEmpty() || password.isEmpty()) {
        errorLabel->setText("Username và Password không được để trống.");
        errorLabel->show();
        return;
    }

    User* newUser = nullptr;
    if (role == "admin") {
        newUser = new Admin(username.toStdString(), password.toStdString());
    } else {
        newUser = new Librarian(username.toStdString(), password.toStdString());
    }

    if (manager.addUser(newUser)) {
        QMessageBox::information(this, "Thành công", "Đã thêm tài khoản " + username);
        accept();
    } else {
        errorLabel->setText("Username đã tồn tại!");
        errorLabel->show();
        delete newUser;
    }
}