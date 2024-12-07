#ifndef SERVER_H
#define SERVER_H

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

public:
    explicit Server(QObject *parent = nullptr);
    ~Server();

    bool startServer(quint16 port);
    void stopServer();
    void sendData(QTcpSocket* client, const QJsonObject &data);
    void incomingConnection(qintptr socketDescriptor);
    void onClientDisconnected();

private slots:
    void receiveData();

private:
    QTcpServer *m_server;
    QList<QTcpSocket*> clients;
    bool m_isRunning = false;
};

#endif // SERVER_H
