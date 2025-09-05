#include "controller.h"

#include <QDataStream>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QJsonArray>

#include <QJsonObject>

Controller::Controller(QObject *parent)
    : QObject(parent)
    , m_serverSocket(new QTcpSocket(this))
{

    connect(m_serverSocket, &QTcpSocket::readyRead, this, &Controller::receiveJson);
    connect(m_serverSocket, &QTcpSocket::disconnected, this, &Controller::clientDisconnected);
    connect(m_serverSocket, &QAbstractSocket::errorOccurred, this, &Controller::errorHandle);
}

bool Controller::setSocketDescriptor(qintptr socketDescriptor) {
    return m_serverSocket->setSocketDescriptor(socketDescriptor);
}

void Controller::disconnect() {
    m_serverSocket->disconnectFromHost();
}

QString Controller::username() const {
    return m_username;
}

void Controller::setUsername(const QString &username) {
    m_username = username;
}

void Controller::receiveJson() {
    QByteArray jsonData;
    QDataStream socketStream(m_serverSocket);
    socketStream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
    for (;;) {
        socketStream.startTransaction();
        socketStream >> jsonData;
        QJsonParseError parseError;
        const QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData, &parseError);
        if (socketStream.commitTransaction()) {

            if (parseError.error == QJsonParseError::NoError) {
                if (jsonDoc.isObject())
                    emit jsonReceived(jsonDoc.object());
                else
                    emit logMessage(QString("Invalid message: ") + QString::fromUtf8(jsonData));
            } else {
                emit logMessage(QString("Invalid message: ") + QString::fromUtf8(jsonData));
            }
        } else {
            break;
        }


    }

}

void Controller::errorHandle(QAbstractSocket::SocketError socketError) {
    if (socketError == QAbstractSocket::RemoteHostClosedError) {
        return;
    }

    qDebug() << "Socket error occurred:" << socketError;
}

void Controller::sendJson(const QJsonObject &json) {
    const QByteArray jsonData = QJsonDocument(json).toJson(QJsonDocument::Compact);
    emit logMessage("Sending to " + username() + " - " + QString::fromUtf8(jsonData));
    QDataStream socketStream(m_serverSocket);
    socketStream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
    socketStream << jsonData;
    m_serverSocket->flush();
}


