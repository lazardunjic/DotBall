#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QJsonObject>

#include "newGameSettings.h"

class Client : public QObject {
    Q_OBJECT
    Q_DISABLE_COPY(Client)

public:
    explicit Client(QObject *parent = nullptr);
    ~Client();

    bool getJoinedStatus();
    NewGameSettings& getSettings();
    void sendReadySignal();
    void leaveGame(const QString &username, const QString &team);
    void sendPressedKeys(QSet<int>* keys);

public slots:
    void connectToServer(const QHostAddress &address, int port);
    void disconnectFromServer();
    void joinGame(const QString &username, const QString &code);
    void sendData(const QJsonObject &data);
    void error(QAbstractSocket::SocketError socketError);

private slots:
    void onReadyRead();

signals:
    void connectedToServer();
    void disconnectedFromServer();
    void hostLeft();
    void joined();
    void joinError(const QString &msg);
    void dataReceived(const QString &sender);
    void playerJoined(const QString &username);
    void playerLeft(const QString &username);
    void playerLeftGame(const QString &username, const QString &team);
    void joinedStatusChanged(bool joined);
    void lobbyUpdated(const QList<QString> &redTeam, const QList<QString> &blueTeam);
    void updatePositions(QPointF posPN1, QPointF posPN2, QPointF posBall, int blueShootCircle, int redShootCircle);
    void updateScoreTime(int goalsPN1,int goalsPN2,int timeLeft);
    void clientGameOver(int goalsPNR, int goalsPNB);
    void setReadyFlag(bool flag);
    void unfreezeGame(float factor, bool flag);
    void leaderboardReceived(const QList<QPair<QString,int>> &leaderboard);
    void readyToCloseConnection();

private:
    QTcpSocket *m_socket;
    NewGameSettings m_settings;
    bool m_joined;
    bool m_hostLeft;
    void jsonReceived(const QJsonObject &doc);
    void addPlayerToTeam(const QString &team, const QString &username);
    void removePlayerFromTeam(const QString &team, const QString &username);
    bool m_readySent = false;

};

#endif // CLIENT_H

