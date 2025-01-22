#include "client.h"
#include "player.h"
#include <QJsonDocument>
#include <QJsonArray>
#include <QDebug>


Client::Client(QObject *parent) : QObject(parent) {
    m_socket = new QTcpSocket(this);
    m_joined = false;
    m_hostLeft = false;

    connect(m_socket, &QTcpSocket::connected, this, &Client::connectedToServer);
    connect(m_socket, &QTcpSocket::disconnected, this, &Client::disconnectedFromServer);
    connect(m_socket, &QTcpSocket::readyRead, this, &Client::onReadyRead);
    connect(m_socket, &QAbstractSocket::errorOccurred, this, &Client::error);
    connect(m_socket, &QTcpSocket::disconnected, this, [this]()->void{m_joined = false;});
}

Client::~Client() {
    disconnectFromServer();
}

void Client::connectToServer(const QHostAddress &address, int port) {

    m_socket->connectToHost(address, port);
    if (!m_socket->waitForConnected(3000)) {
        emit joinError("Unable to connect to server. Server might not be running.");
        return;
    }

    qDebug() << "Successfully connected to server.";
    emit connectedToServer();
}

void Client::disconnectFromServer() {
    if (m_socket->isOpen()) {
        QByteArray disconnectMessage = "Disconnecting...";
        m_socket->write(disconnectMessage);
        m_socket->flush();

        m_socket->disconnectFromHost();

        if (m_socket->state() != QAbstractSocket::UnconnectedState) {
            m_socket->waitForDisconnected();
        }

        m_socket->close();
        qDebug() << "Disconnected from server.";
    }
}

void Client::error(QAbstractSocket::SocketError socketError) {
    if (m_hostLeft && socketError == QAbstractSocket::RemoteHostClosedError) {
        qDebug() << "Connection closed by host.";
        emit hostLeft();
    }else{
        qDebug() << "Socket error occurred:" << socketError;
    }
}

//Join game
void Client::joinGame(const QString &username, const QString &code){
    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        QDataStream clientStream(m_socket);
        clientStream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
        QJsonObject message;
        message[QStringLiteral("type")] = QStringLiteral("join");
        message[QStringLiteral("username")] = username;
        message[QStringLiteral("code")] = code;
        clientStream << QJsonDocument(message).toJson(QJsonDocument::Compact);
    }
}

bool Client::getJoinedStatus(){
    return m_joined;
}

//Communication
void Client::jsonReceived(const QJsonObject &doc) {
    QString messageType = doc["type"].toString();

    if(messageType == "host_left"){
        m_hostLeft = true;

    }else if (messageType == "join_status") {
        QString status = doc["status"].toString();
        QString message = doc["message"].toString();

        if (status == "accepted") {
            m_joined = true;
            emit joinedStatusChanged(m_joined);
            qDebug() << "Join successful:" << message;

        } else if (status == "rejected") {
            m_joined = false;
            emit joinedStatusChanged(m_joined);
            qDebug() << "Join failed:" << message;
        }

    }else if (messageType == "settings_update"){
        int playersPerTeam = doc["players_per_team"].toInt();
        //int maxGoals = doc["max_goals"].toInt();
        //int timeLimit = doc["time_limit"].toInt();
        //QString gameMode = doc["game_mode"].toString();
        m_settings.setNumOfPlayers(playersPerTeam);


        //if (gameMode == "timer") {
        //    m_settings.setTimerMode(timeLimit);
        //} else if (gameMode == "goals") {
        //    m_settings.setGoalLimitMode(maxGoals);
        //}

    }else if (messageType == "lobby_update") {
        qDebug() << "received update from server";
        QJsonArray redTeamArray = doc["red_team"].toArray();
        QJsonArray blueTeamArray = doc["blue_team"].toArray();

        QList<QString> redTeam;
        QList<QString> blueTeam;

        for (const QJsonValue &value : redTeamArray) {
            QJsonObject playerObject = value.toObject();
            redTeam.append(playerObject["username"].toString());
        }

        for (const QJsonValue &value : blueTeamArray) {
            QJsonObject playerObject = value.toObject();
            blueTeam.append(playerObject["username"].toString());
        }

        emit lobbyUpdated(redTeam, blueTeam);
    }
    else if (messageType == "start_game") {
        qDebug() << "Server signaled that the game is starting!";
    }else {
        qDebug() << "Unknown message type received:" << messageType;
    }

}

void Client::onReadyRead(){
    QByteArray jsonData;
    QDataStream socketStream(m_socket);
    socketStream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
    for (;;) {
        socketStream.startTransaction();
        socketStream >> jsonData;

        if (socketStream.commitTransaction()) {
            QJsonParseError parseError;
            const QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData, &parseError);
            if (parseError.error == QJsonParseError::NoError) {
                if (jsonDoc.isObject())
                    jsonReceived(jsonDoc.object());
            }
        } else {
            break;
        }
    }
}

void Client::sendData(const QJsonObject &data){
    if (data.isEmpty())
        return;

    QDataStream clientStream(m_socket);
    clientStream.setVersion(QDataStream::Qt_DefaultCompiledVersion);

    clientStream << QJsonDocument(data).toJson(QJsonDocument::Compact);
}

void Client::sendReadySignal() {

    if (m_readySent) {
        qDebug() << "Ready signal already sent, ignoring...";
        return;
    }
    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        QJsonObject readyMessage;
        readyMessage["type"] = "ready";
        sendData(readyMessage);
        qDebug() << "Ready signal sent to server.";
        m_readySent=true;
    }
}

NewGameSettings& Client::getSettings(){
    return m_settings;
}
