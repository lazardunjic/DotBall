#ifndef SERVER_H
#define SERVER_H

#include "controller.h"
#include "newGameSettings.h"

#include <QTcpServer>
#include <QTcpSocket>
#include <QHostAddress>
#include <QDebug>
#include <QObject>
#include <QJsonObject>
#include <QJsonDocument>

class Server : public QTcpServer
{
    Q_OBJECT
    Q_DISABLE_COPY(Server)

public:
    explicit Server(QObject *parent = nullptr);
    ~Server();
    void notifyHostLeft();
    void updateLobby(QList<QString> &red, QList<QString> &blue, const QString from);
    void startNewGame();
    void setSettings(NewGameSettings &settings);
    void updateSettings();

protected:
    void incomingConnection(qintptr socketDescriptor) override;

signals:
    void logMessage(const QString &msg);
    void lobbyUpdated(const QList<QString> &redTeam, const QList<QString> &blueTeam);

public slots:
    bool startServer(quint16 port);
    void stopServer();
    void sendCode(const QString &code);

private slots:
    void broadcast(const QJsonObject &msg, Controller *exclude);
    void jsonReceived(Controller *sender, const QJsonObject &doc);
    void userDisconnected(Controller *sender);
    void userError(Controller *sender);

private:
    void dataReceived(Controller *sender, const QJsonObject &doc);
    void sendJson(Controller *dest, const QJsonObject &msg);
    void sendGameCodeToClient();

    QVector<Controller *> m_clients;
    NewGameSettings m_settings;
    bool m_isRunning = false;
    int m_readyCount = 0;
    int m_requiredReadyCount = 0;
};

#endif // SERVER_H
