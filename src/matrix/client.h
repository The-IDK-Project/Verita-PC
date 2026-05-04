#ifndef MATRIX_CLIENT_H
#define MATRIX_CLIENT_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantList>

class MatrixClient : public QObject
{
    Q_OBJECT
public:
    explicit MatrixClient(QObject *parent = nullptr);

    QString accessToken() const;
    QString userId() const;
    QString homeserver() const;

public slots:
    void login(const QString &homeserver, const QString &username, const QString &password);
    void sendMessage(const QString &roomId, const QString &message);
    void fetchJoinedRooms();
    void fetchRoomMessages(const QString &roomId, int limit = 10);

signals:
    void loggedIn();
    void loginError(const QString &message);
    void messageSent(const QString &roomId);
    void sendMessageError(const QString &roomId, const QString &message);
    void joinedRoomsReceived(const QStringList &roomIds);
    void joinedRoomsError(const QString &message);
    void roomMessagesReceived(const QString &roomId, const QVariantList &messages);
    void roomMessagesError(const QString &roomId, const QString &message);

private:
    QString m_accessToken;
    QString m_userId;
    QString m_homeserver;
};

#endif // MATRIX_CLIENT_H
