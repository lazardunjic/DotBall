#ifndef SERVER_H
#define SERVER_H

#include <QTcpServer>
#include <QTcpSocket>
#include <QJsonObject>

class Server : public QTcpServer
{
    Q_OBJECT

public:
    explicit Server(QObject *parent = nullptr);
    ~Server();

    void startServer();
    void stopServer();
    void sendData(QTcpSocket* client, const QJsonObject &data);

private slots:
    void receiveData();

private:
    QTcpServer *m_server;
    QList<QTcpSocket*> clients;
};

#endif // SERVER_H
