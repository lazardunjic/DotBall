#include "client.h"
#include <QJsonDocument>
#include <QDebug>

Client::Client(QObject *parent) : QObject(parent) {
    m_socket = new QTcpSocket(this);
    m_joined = false;

    connect(m_socket, &QTcpSocket::connected, this, &Client::connectedToServer);
    connect(m_socket, &QTcpSocket::disconnected, this, &Client::disconnectedFromServer);
    connect(m_socket, &QTcpSocket::disconnected, this, [this]()->void{m_joined = false;});
    connect(m_socket, &QTcpSocket::readyRead, this, &Client::onReadyRead);
}

Client::~Client() {
    disconnectFromServer();
}

void Client::connectToServer(const QString &ipAddress, int port) {
    m_socket->connectToHost(ipAddress, port);
    if (!m_socket->waitForConnected(3000)) {
        emit errorMessage("Unable to connect to server. Server might not be running.");
        return;
    }

    qDebug() << "Successfully connected to server.";
    emit connectedToServer();
}

void Client::disconnectFromServer() {
    if (m_socket->isOpen()) {
        m_socket->close();
        qDebug() << "Disconnected from server.";
    }
}

bool Client::decode(const QString &code, QString &ipAddress, quint16 &port) {
    QByteArray data = QByteArray::fromHex(code.toUtf8());
    if (data.size() != 6) {
        qDebug() << "Invalid code format." << data.size();
        return false;
    }

    QDataStream stream(data);
    stream.setByteOrder(QDataStream::BigEndian);

    quint32 ip;
    stream >> ip >> port;
    qDebug() << port;
    QHostAddress address(ip);
    ipAddress = address.toString();
    qDebug() << ipAddress;
    return true;
}

void Client::joinGame(const QString &username, const QString &code){
    QString ipAddress;
    quint16 port;

    if(!decode(code, ipAddress, port)) {
        emit errorMessage("Invalid code format. Please check and try again.");
        return;
    }

    connectToServer(ipAddress, port);

    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        QDataStream clientStream(m_socket);
        clientStream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
        QJsonObject message;
        message[QStringLiteral("type")] = QStringLiteral("join");
        message[QStringLiteral("username")] = username;
        clientStream << QJsonDocument(message).toJson(QJsonDocument::Compact);
    }
}

void Client::onReadyRead(){
    QByteArray data = m_socket->readAll();
    qDebug() << "Data received:" << data;
}


void Client::sendData(const QJsonObject &data) {
    //todo
}

void Client::receiveData() {
    //todo
}
