#include "mainwindow.h"
#include "matrix/client.h"
#include <QListView>
#include <QTextEdit>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QActionGroup>
#include <QFile>
#include <QApplication>
#include <QStringListModel>
#include <QEvent>
#include <QKeyEvent>
#include <QVariantMap>
#include <QItemSelectionModel>

MainWindow::MainWindow(MatrixClient *client, QWidget *parent)
    : QMainWindow(parent), m_client(client)
{
    serverModel = new QStringListModel(this);
    channelModel = new QStringListModel(this);
    userModel = new QStringListModel(this);
    QWidget *centralWidget = new QWidget(this);
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    serverList = new QListView(this);
    serverList->setFixedWidth(70);
    serverList->setModel(serverModel);
    mainLayout->addWidget(serverList);
    QWidget *contentWidget = new QWidget(this);
    QVBoxLayout *contentLayout = new QVBoxLayout(contentWidget);
    channelList = new QListView(this);
    channelList->setFixedHeight(150);
    channelList->setModel(channelModel);
    contentLayout->addWidget(channelList);
    chatArea = new QTextEdit(this);
    chatArea->setReadOnly(true);
    contentLayout->addWidget(chatArea);
    messageInput = new QTextEdit(this);
    messageInput->setFixedHeight(50);
    messageInput->installEventFilter(this);
    contentLayout->addWidget(messageInput);
    mainLayout->addWidget(contentWidget);
    userList = new QListView(this);
    userList->setFixedWidth(150);
    userList->setModel(userModel);
    mainLayout->addWidget(userList);
    setCentralWidget(centralWidget);
    resize(1024, 768);
    createMenus();
    loadStyleSheet(":/dark.qss");
    populateDummyData();

    connect(m_client, &MatrixClient::joinedRoomsReceived, this, &MainWindow::updateRoomList);
    connect(m_client, &MatrixClient::roomMessagesReceived, this, &MainWindow::displayRoomMessages);
    connect(channelList->selectionModel(), &QItemSelectionModel::currentChanged, this, &MainWindow::onRoomSelected);
}

MainWindow::~MainWindow() {}

void MainWindow::onRoomSelected(const QModelIndex &index)
{
    if (!index.isValid()) return;
    m_currentRoomId = channelModel->data(index, Qt::DisplayRole).toString();
    chatArea->clear();
    chatArea->append(QString("<i>Fetching history for %1...</i>").arg(m_currentRoomId));
    m_client->fetchRoomMessages(m_currentRoomId, 50); // Fetch last 50 messages
}

void MainWindow::displayRoomMessages(const QString &roomId, const QVariantList &messages)
{
    if (roomId != m_currentRoomId) return; // Ignore messages for other rooms

    chatArea->clear();
    for (const QVariant &msgVar : messages) {
        QVariantMap msg = msgVar.toMap();
        QString sender = msg["sender"].toString();
        QString body = msg["body"].toString();
        chatArea->append(QString("<b>%1</b>: %2").arg(sender).arg(body));
    }
}

void MainWindow::updateRoomList(const QStringList &roomIds)
{
    channelModel->setStringList(roomIds);
    if (!roomIds.isEmpty()) {
        channelList->setCurrentIndex(channelModel->index(0, 0));
    }
}

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == messageInput && event->type() == QEvent::KeyPress) {
        QKeyEvent *keyEvent = static_cast<QKeyEvent *>(event);
        if (keyEvent->key() == Qt::Key_Return && !(keyEvent->modifiers() & Qt::ShiftModifier)) {
            handleSendMessage();
            return true;
        }
    }
    return QMainWindow::eventFilter(obj, event);
}

void MainWindow::handleSendMessage()
{
    QString message = messageInput->toPlainText().trimmed();
    if (!message.isEmpty() && !m_currentRoomId.isEmpty()) {
        m_client->sendMessage(m_currentRoomId, message);
        chatArea->append(QString("<b>%1</b>: %2").arg(m_client->userId()).arg(message));
        messageInput->clear();
    }
}

void MainWindow::populateDummyData()
{
    QStringList servers; servers << "M"; serverModel->setStringList(servers);
    QStringList users; users << "Alice" << "Bob"; userModel->setStringList(users);
    chatArea->append("<i>Welcome! Please log in.</i>");
}

void MainWindow::createMenus()
{
    QMenu *viewMenu = menuBar()->addMenu(tr("&View"));
    QMenu *themeMenu = viewMenu->addMenu(tr("&Theme"));
    QActionGroup *themeGroup = new QActionGroup(this);
    connect(themeGroup, &QActionGroup::triggered, this, &MainWindow::switchTheme);
    darkThemeAction = new QAction(tr("&Dark"), this);
    darkThemeAction->setCheckable(true);
    darkThemeAction->setChecked(true);
    darkThemeAction->setData(":/dark.qss");
    themeMenu->addAction(darkThemeAction);
    themeGroup->addAction(darkThemeAction);
    lightThemeAction = new QAction(tr("&Light"), this);
    lightThemeAction->setCheckable(true);
    lightThemeAction->setData(":/light.qss");
    themeMenu->addAction(lightThemeAction);
    themeGroup->addAction(lightThemeAction);
}

void MainWindow::switchTheme(QAction *action)
{
    loadStyleSheet(action->data().toString());
}

void MainWindow::loadStyleSheet(const QString &sheetName)
{
    QFile file(sheetName);
    if (file.open(QFile::ReadOnly | QFile::Text)) {
        qApp->setStyleSheet(file.readAll());
        file.close();
    }
}
