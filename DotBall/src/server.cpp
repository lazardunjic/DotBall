#include "server.h"

#include <QJsonDocument>

Server::Server(QObject *parent) : QTcpServer(parent) {
    m_server = new QTcpServer(this);
}

Server::~Server() {
    stopServer();
    delete m_server;
}

bool Server::startServer(quint16 port) {
    if (!this->listen(QHostAddress::Any, port)) {
        qDebug() << "Error: Unable to start server on port" << port;
        return false;
    }
    qDebug() << "Server started on port" << port;
    m_isRunning = true;
    return true;
}

void Server::stopServer() {
    if(!m_isRunning) {
        return;
    }

    if (this->isListening()) {
        this->close();
    }

    for (QTcpSocket *client : clients) {
        client->disconnectFromHost();
        if (client->state() != QAbstractSocket::UnconnectedState) {
            client->waitForDisconnected();
        }
        client->deleteLater();
    }
    clients.clear();

    m_isRunning = false;
    qDebug() << "Server stopped.";
}

void Server::incomingConnection(qintptr socketDescriptor) {
    QTcpSocket *clientSocket = new QTcpSocket(this);
    if (clientSocket->setSocketDescriptor(socketDescriptor)) {
        connect(clientSocket, &QTcpSocket::disconnected, this, &Server::onClientDisconnected);
        clients.append(clientSocket);
        qDebug() << "New client connected!";
    } else {
        delete clientSocket;
    }
}

void Server::onClientDisconnected() {
    QTcpSocket *client = qobject_cast<QTcpSocket*>(sender());
    if (client) {
        clients.removeAll(client);
        client->deleteLater();
        qDebug() << "Client disconnected!";
    }
}

void Server::receiveData() {

}

void Server::sendData(QTcpSocket* client, const QJsonObject &data) {

}
