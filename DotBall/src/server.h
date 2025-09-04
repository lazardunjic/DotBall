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
    void updateLobby(QList<QString> &red, QList<QString> &blue, const QString from, Controller *excludeClient);
    void startNewGame();
    void setSettings(NewGameSettings &settings);
    void updateClientSettings();
    void notifyPlayerJoined(const QString &username);
    void notifyPlayerLeftGame(const QString &username, const QString &team);

    void sendPositions(QPointF posPN1, QPointF posPN2, QPointF posBall);
    void sendScoreTime(int goalsPN1,int goalsPN2,int timeLeft);
    void sendGameOver(int goalsPNR, int goalsPNB);
    void gameReady();

    QSet<int> getClientPressedKeys() const;

    void sendLeaderboard(Controller *exclude = nullptr);
    QList<QPair<QString,int>> getLeaderboard() const { return m_leaderboard; }
    void loadLeaderboard();                    // učitavanje iz fajla




protected:
    void incomingConnection(qintptr socketDescriptor) override;

signals:
    void logMessage(const QString &msg);
    void lobbyUpdated(const QList<QString> &redTeam, const QList<QString> &blueTeam);
    void playerJoined(const QString &username);
    void playerLeftGame(const QString &username, const QString &team);
    void winnerDeclared(const QString &username);
    void leaderboardUpdated(const QList<QPair<QString,int>> &leaderboard);



public slots:
    bool startServer(quint16 port);
    void stopServer();
    void updateLeaderboard(const QString &winner); // ažurira leaderboard


private slots:
    void broadcast(const QJsonObject &msg, Controller *exclude);
    void jsonReceived(Controller *sender, const QJsonObject &doc);
    void userDisconnected(Controller *sender);
    void userError(Controller *sender);

private:
    void dataReceived(Controller *sender, const QJsonObject &doc);
    void sendJson(Controller *dest, const QJsonObject &msg);
    void sendGameCodeToClient();
    void removeFromList(QList<QString> &list, const QString &value);

    QVector<Controller *> m_clients;
    NewGameSettings m_settings;
    bool m_isRunning = false;
    int m_readyCount = 0;
    int m_requiredReadyCount = 0;
    QList<QString> m_redTeam;
    QList<QString> m_blueTeam;
    QSet<int> clientPressedKeys;

    QList<QPair<QString,int>> m_leaderboard;  // lista globalnog leaderboarda
    void saveLeaderboard();                    // čuvanje u fajl
    QString currentDir;


};

#endif // SERVER_H
