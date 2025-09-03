#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <QObject>
#include <QTcpSocket>

class Controller : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(Controller)

public:
    explicit Controller(QObject *parent = nullptr);
    virtual bool setSocketDescriptor(qintptr socketDescriptor);

    QString username() const; //get
    void setUsername(const QString &userName); //set
    void sendJson(const QJsonObject &jsonData);

signals:
    void jsonReceived(const QJsonObject &jsonDoc);
    void clientDisconnected();
    void logMessage(const QString &msg);
    void error();
    void leaderboardReceived(const QList<QPair<QString,int>> &leaderboard);


public slots:
    void disconnect();
    void errorHandle(QAbstractSocket::SocketError socketError);

private slots:
    void receiveJson();

private:
    QTcpSocket *m_serverSocket;
    QString m_username;
};

#endif // CONTROLLER_H
