#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QJsonObject>

#include "lobbywindow.h"
class Client : public QObject {
    Q_OBJECT
    Q_DISABLE_COPY(Client)

public:
    explicit Client(QObject *parent = nullptr);
    ~Client();
    bool getJoinedStatus();
    void setLobbyWindow(LobbyWindow *lobbyWindow);
    void sendReadySignal();


public slots:
    void connectToServer(const QHostAddress &address, int port);
    void disconnectFromServer();
    void joinGame(const QString &username, const QString &code);
    void sendData(const QJsonObject &data);
    void error(QAbstractSocket::SocketError socketError);

private slots:
    void onReadyRead(); //ako ima podataka za preuzimanje, preuzima ih

signals:
    void connectedToServer();
    void disconnectedFromServer();
    void hostLeft();
    void joined();
    void joinError(const QString &msg);
    void dataReceived(const QString &sender); //client prima podatke, izvuci podatke iz jsona i proslediti client-u da azurira, nije potpun potpis, TODO: DORADITI
    void playerJoined(const QString &username);
    void playerLeft(const QString &username);
    void joinedStatusChanged(bool joined);
    void lobbyUpdated(const QList<QString> &redTeam, const QList<QString> &blueTeam);

private:
    QTcpSocket *m_socket;
    bool m_joined;
    bool m_hostLeft;
    void jsonReceived(const QJsonObject &doc); //obrada podataka sa servera
    void addPlayerToTeam(const QString &team, const QString &username);
    void removePlayerFromTeam(const QString &team, const QString &username);
    LobbyWindow *m_lobbyWindow;
    bool m_readySent = false; // Praćenje da li je klijent već poslao signal "ready"

};

#endif // CLIENT_H

