#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QJsonObject>

class Client : public QObject {
    Q_OBJECT

public:
    explicit Client(QObject *parent = nullptr);
    ~Client();

    void connectToServer(const QString &ipAddress, int port);
    void disconnectFromServer();
    void sendData(const QJsonObject &data);

signals:
    void errorMessage(const QString &error);
    void dataReceived(const QJsonObject &data);

private slots:
    void receiveData();

private:
    QTcpSocket *m_socket;
};

#endif // CLIENT_H
