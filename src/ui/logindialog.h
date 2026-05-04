#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>

class QLineEdit;

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);

signals:
    void loginRequested(const QString &homeserver, const QString &username, const QString &password);

private:
    QLineEdit *homeserverEdit;
    QLineEdit *usernameEdit;
    QLineEdit *passwordEdit;
};

#endif // LOGINDIALOG_H
