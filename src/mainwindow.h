#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStringList>
#include <QVariantList>

class QListView;
class QTextEdit;
class QAction;
class QStringListModel;
class MatrixClient;
class QModelIndex;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(MatrixClient *client, QWidget *parent = nullptr);
    ~MainWindow();

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    void switchTheme(QAction *action);
    void handleSendMessage();
    void updateRoomList(const QStringList &roomIds);
    void onRoomSelected(const QModelIndex &index);
    void displayRoomMessages(const QString &roomId, const QVariantList &messages);

private:
    void createMenus();
    void loadStyleSheet(const QString &sheetName);
    void populateDummyData();

    // Core
    MatrixClient *m_client;
    QString m_currentRoomId;

    // UI Widgets
    QListView *serverList;
    QListView *channelList;
    QTextEdit *chatArea;
    QListView *userList;
    QTextEdit *messageInput;

    // Models
    QStringListModel *serverModel;
    QStringListModel *channelModel;
    QStringListModel *userModel;

    // Actions
    QAction *darkThemeAction;
    QAction *lightThemeAction;
};

#endif // MAINWINDOW_H
