#include "server.h"
#include <QJsonDocument>

Server::Server(QObject *parent) : QTcpServer(parent) {
    m_server = new QTcpServer(this);
}

Server::~Server() {
    stopServer();  // Zaustavi server pre brisanja
    delete m_server;
}

void Server::startServer() {

}

void Server::stopServer() {
    foreach(QTcpSocket* client, clients) {
        client->close();
    }
    m_server->close();
}

void Server::receiveData() {

}

void Server::sendData(QTcpSocket* client, const QJsonObject &data) {

}
