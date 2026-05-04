#include <QApplication>
#include "mainwindow.h"
#include "ui/logindialog.h"
#include "matrix/client.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    MatrixClient matrixClient;
    MainWindow w(&matrixClient);
    LoginDialog loginDialog;

    QObject::connect(&loginDialog, &LoginDialog::loginRequested, &matrixClient, &MatrixClient::login);
    QObject::connect(&matrixClient, &MatrixClient::loggedIn, &w, &MainWindow::show);
    QObject::connect(&matrixClient, &MatrixClient::loggedIn, &matrixClient, &MatrixClient::fetchJoinedRooms);

    if (loginDialog.exec() != QDialog::Accepted) {
        return 0; // User cancelled login
    }

    return a.exec();
}
