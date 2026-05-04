#include "logindialog.h"
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>

LoginDialog::LoginDialog(QWidget *parent) : QDialog(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    homeserverEdit = new QLineEdit(this);
    homeserverEdit->setPlaceholderText("Homeserver URL (e.g., https://matrix.org)");
    layout->addWidget(new QLabel("Homeserver:", this));
    layout->addWidget(homeserverEdit);

    usernameEdit = new QLineEdit(this);
    usernameEdit->setPlaceholderText("Username");
    layout->addWidget(new QLabel("Username:", this));
    layout->addWidget(usernameEdit);

    passwordEdit = new QLineEdit(this);
    passwordEdit->setEchoMode(QLineEdit::Password);
    passwordEdit->setPlaceholderText("Password");
    layout->addWidget(new QLabel("Password:", this));
    layout->addWidget(passwordEdit);

    QPushButton *loginButton = new QPushButton("Login", this);
    layout->addWidget(loginButton);

    connect(loginButton, &QPushButton::clicked, this, [this]() {
        emit loginRequested(homeserverEdit->text(), usernameEdit->text(), passwordEdit->text());
        accept();
    });

    setLayout(layout);
}
