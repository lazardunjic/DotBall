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

    bool decode(const QString &code, QString &ipAddress, quint16 &port);

public slots:
    void connectToServer(const QString &ipAddress, int port);
    void disconnectFromServer();
    void joinGame(const QString &username, const QString &code);
    void sendData(const QJsonObject &data);

private slots:
    void onReadyRead();

signals:
    void connectedToServer();
    void disconnectedFromServer();
    void errorMessage(const QString &error);
    void dataReceived(const QJsonObject &data);

private slots:
    void receiveData();

private:
    QTcpSocket *m_socket;
    bool m_joined;
};

#endif // CLIENT_H
