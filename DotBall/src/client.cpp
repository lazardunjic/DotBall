#include "client.h"
#include <QJsonDocument>
#include <QJsonArray>
#include <QDebug>
#include <qpoint.h>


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

void Client::joinGame(const QString &username, const QString &code){
    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        QDataStream clientStream(m_socket);
        clientStream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
        QJsonObject message;
        message[QStringLiteral("type")] = QStringLiteral("join_game");
        message[QStringLiteral("username")] = username;
        message[QStringLiteral("code")] = code;
        clientStream << QJsonDocument(message).toJson(QJsonDocument::Compact);
    }
}

bool Client::getJoinedStatus(){
    return m_joined;
}

void Client::jsonReceived(const QJsonObject &doc) {
    QString messageType = doc["type"].toString();

    if(messageType == "host_left"){
        m_hostLeft = true;

    }else if (messageType == "join_status") {
        QString status = doc["status"].toString();
        QString message = doc["message"].toString();

        if (status == "accepted") {
            QString username = doc["username"].toString();
            m_joined = true;
            qDebug() << "Join successful:" << message;

            QStringList redTeam;
            QJsonArray redTeamArray = doc["red_team"].toArray();
            for (const QJsonValue &player : redTeamArray) {
                redTeam.append(player.toString());
            }

            QStringList blueTeam;
            QJsonArray blueTeamArray = doc["blue_team"].toArray();
            for (const QJsonValue &player : blueTeamArray) {
                blueTeam.append(player.toString());
            }

            emit lobbyUpdated(redTeam, blueTeam);
            emit playerJoined(username);
            emit joinedStatusChanged(m_joined);

        } else if (status == "rejected") {
            m_joined = false;
            emit joinedStatusChanged(m_joined);
            qDebug() << "Join failed:" << message;
        }

    }else if(messageType == "join_notification"){
        QString message = doc["message"].toString();
        qDebug() << message;

    }else if(messageType == "leave_game"){
        QString username = doc["username"].toString();
        QString team = doc["team"].toString();

        emit playerLeftGame(username, team);

    }else if (messageType == "settings_update"){
        int playersPerTeam = doc["players_per_team"].toInt();

        QString gameMode = doc["mode"].toString();

        // if(gameMode == "time"){
        //     int timeLimit = doc["limit"].toInt();

        //     m_settings.setTimerMode(timeLimit);
        // }else{
        //     int goalLimit = doc["limit"].toInt();
        //     m_settings.setGoalLimitMode(goalLimit);
        // }

    }else if (messageType == "lobby_update") {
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

    }else if (messageType == "start_game") {
        qDebug() << "Server signaled that the game is starting!";

    }else if(messageType == "positions"){
        QJsonObject player1 = doc["player1"].toObject();
        double p1x = player1["x"].toDouble();
        double p1y = player1["y"].toDouble();
        int blueShootCircle = player1["shootCircle"].toInt();

        QJsonObject player2 = doc["player2"].toObject();
        double p2x = player2["x"].toDouble();
        double p2y = player2["y"].toDouble();
        int redShootCircle = player2["shootCircle"].toInt();

        QJsonObject ball = doc["ball"].toObject();
        double bx = ball["x"].toDouble();
        double by = ball["y"].toDouble();

        QPointF posPN1(p1x, p1y);
        QPointF posPN2(p2x, p2y);
        QPointF posBall(bx, by);

        emit updatePositions(posPN1, posPN2, posBall, blueShootCircle, redShootCircle);

    }else if(messageType == "ready"){

        emit setReadyFlag(true);

    }else if(messageType == "scoretime"){
        QJsonObject score = doc["score"].toObject();

        int goalsPN1 = score["goalsPN1"].toInt();
        int goalsPN2 = score["goalsPN2"].toInt();
        int timeLeft = doc["timeLeft"].toInt();

        emit updateScoreTime(goalsPN1, goalsPN2, timeLeft);

    }else if (messageType == "game_over") {
        int goalsPNR = doc["goalsPNR"].toInt();
        int goalsPNB = doc["goalsPNB"].toInt();
        emit clientGameOver(goalsPNR, goalsPNB);

    }else{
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
    }else {
        qDebug() << "Socket NOT connected, cannot send ready.";
    }

}

void Client::leaveGame(const QString &username, const QString &team) {
    QJsonObject msg;
    msg["type"] = "leave_notification";
    msg["username"] = username;
    msg["team"] = team;

    sendData(msg);
    disconnectFromServer();
}

void Client::sendPressedKeys(QSet<int>* keys)
{
    if (!keys) {
        qWarning() << "pressedKeys() returned nullptr!";
        return;
    }

    QJsonArray jsonKeys;
    for (int key : *keys) {
        jsonKeys.append(key);
    }

    QJsonObject json;
    json["type"] = "keys";
    json["keys"] = jsonKeys;


    sendData(json);
}

NewGameSettings& Client::getSettings(){
    return m_settings;
}

