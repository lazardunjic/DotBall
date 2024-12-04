#include "client.h"
#include <QJsonDocument>
#include <QDebug>

Client::Client(QObject *parent) : QObject(parent) {
    m_socket = new QTcpSocket(this);

    //todo
}

Client::~Client() {
    disconnectFromServer();
}

void Client::connectToServer(const QString &ipAddress, int port) {
    m_socket->connectToHost(ipAddress, port);
    if (m_socket->waitForConnected(3000)) {
        qDebug() << "Connected to server!";
    } else {
        emit errorMessage("Connection failed: " + m_socket->errorString());
    }
}

void Client::disconnectFromServer() {
    if (m_socket->isOpen()) {
        m_socket->close();
        qDebug() << "Disconnected from server.";
    }
}

void Client::sendData(const QJsonObject &data) {
    //todo
}

void Client::receiveData() {
    //todo
}
