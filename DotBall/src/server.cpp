#include "server.h"
#include "controller.h"
#include "newGameSettings.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QJsonArray>
#include <QTimer>
#include <QSet>
#include <QList>
#include <QString>

Server::Server(QObject *parent)
    : QTcpServer(parent)
{
    m_requiredReadyCount=m_settings.numOfPlayers();
}

Server::~Server()
{
    stopServer();
}

bool Server::startServer(quint16 port){
    if (!this->listen(QHostAddress::Any, port)) {
        qDebug() << "Error: Unable to start server on port" << port;
        return false;
    }
    qDebug() << "Server started on port" << port;
    m_isRunning = true;

    return true;
}

void Server::stopServer(){
    if (m_isRunning) {
        for (Controller *worker : qAsConst(m_clients)) {
            worker->disconnect();
            worker->deleteLater();
        }
        m_clients.clear();

        this->close();
        m_isRunning = false;

        qDebug() << "Server stopped.";
    } else {
        return;
    }
}

void Server::incomingConnection(qintptr socketDescriptor) {

    Controller *worker = new Controller(this);
    if (!worker->setSocketDescriptor(socketDescriptor)) {
        worker->deleteLater();
        return;
    }

    connect(worker, &Controller::clientDisconnected, this, std::bind(&Server::userDisconnected, this, worker));
    connect(worker, &Controller::error, this, std::bind(&Server::userError, this, worker));
    connect(worker, &Controller::jsonReceived, this, std::bind(&Server::jsonReceived, this, worker, std::placeholders::_1));
    connect(worker, &Controller::logMessage, this, &Server::logMessage);

    m_clients.append(worker);
    emit logMessage(QStringLiteral("New client Connected"));
}

void Server::userDisconnected(Controller *sender) {

    m_clients.removeAll(sender);
    sender->deleteLater();
}

void Server::userError(Controller *sender)
{
    Q_UNUSED(sender)
    emit logMessage(QString("Error: "));
}

void Server::broadcast(const QJsonObject &message, Controller *exclude) {
    //qDebug() << "Broadcasting message:" << QJsonDocument(message).toJson(QJsonDocument::Compact);
    for (Controller *worker : m_clients) {
        if (worker == exclude)
            continue;

        sendJson(worker, message);
    }
}

void Server::notifyHostLeft() {
    QJsonObject msg;
    msg["type"] = "host_left";
    broadcast(msg, nullptr);
}


void Server::sendJson(Controller *destination, const QJsonObject &message) {
    Q_ASSERT(destination);
    destination->sendJson(message);
}

void Server::jsonReceived(Controller *sender, const QJsonObject &json) {
    Q_ASSERT(sender);

    QString messageType = json["type"].toString();

    if (messageType == "join") {
        QString username = json["username"].toString();
        QString receivedCode = json["code"].toString();

        QString hostCode = m_settings.generatedCode();

        QJsonObject response;

        if (hostCode == receivedCode) {
            response["type"] = "join_status";
            response["status"] = "accepted";
            response["message"] = "Successfully joined the game!";
            //response["red_team"]
            //response["blue_team"]
            sender->setUsername(username);
            updateSettings();
        } else {
            response["type"] = "join_status";
            response["status"] = "rejected";
            response["message"] = "Invalid game code.";
        }

        sendJson(sender, response);

    }else if(messageType == "team_selection") {
        QString username = json["username"].toString();
        QString team = json["team"].toString();

        QList<QString> redTeam;
        QJsonArray redArray = json["redTeam"].toArray();
        for (const QJsonValue &value : redArray) {
            redTeam.append(value.toString());
        }

        QList<QString> blueTeam;
        QJsonArray blueArray = json["blueTeam"].toArray();
        for (const QJsonValue &value : blueArray) {
            blueTeam.append(value.toString());
        }

        if (team == "red") {
            redTeam.append(username);
        }else if (team == "blue") {
            blueTeam.append(username);
        }

        updateLobby(redTeam, blueTeam, "client");

    }else if(messageType == "remove_from_team") {

        QString username = json["username"].toString();
        QString team = json["team"].toString();

        QList<QString> redTeam;
        QJsonArray redArray = json["redTeam"].toArray();
        for (const QJsonValue &value : redArray) {
            redTeam.append(value.toString());
        }

        QList<QString> blueTeam;
        QJsonArray blueArray = json["blueTeam"].toArray();
        for (const QJsonValue &value : blueArray) {
            blueTeam.append(value.toString());
        }

        if (team == "red") {
            redTeam.removeIf([&username](const QString &player) {  return player == username;  });
        }else if (team == "blue") {
            blueTeam.removeIf([&username](const QString &player) {  return player == username;  });
        }

        updateLobby(redTeam, blueTeam, "client");

    }else if (messageType == "ready") {
        m_readyCount++;
        qDebug() << "Ready signal received. Current count:" << m_readyCount;

        // Proveri da li su svi igrači spremni
        if (m_readyCount >= m_requiredReadyCount) {

            startNewGame();
        }
    }

}

void Server::sendCode(const QString &code){
    m_settings.setGeneratedKey(code);

    QJsonObject msg;
    msg["type"] = "code_update";
    msg["code"] = code;

    broadcast(msg, nullptr);
}

//Lobby
void Server::updateLobby(QList<QString> &red, QList<QString> &blue, const QString from) {
    QJsonObject lobbyState;
    QJsonArray redTeamArray, blueTeamArray;

    for (const QString &player : red) {
        QJsonObject playerObject;
        playerObject["username"] = player;
        redTeamArray.append(playerObject);
    }

    for (const QString &player : blue) {
        QJsonObject playerObject;
        playerObject["username"] = player;
        blueTeamArray.append(playerObject);
    }

    lobbyState["type"] = "lobby_update";
    lobbyState["red_team"] = redTeamArray;
    lobbyState["blue_team"] = blueTeamArray;

    broadcast(lobbyState, nullptr);

    if(from == "client")
        emit lobbyUpdated(red, blue);
}

void Server::startNewGame() {
    QJsonObject startMessage;
    startMessage["type"] = "start_game";
    startMessage["message"] = "Game is starting!";
    broadcast(startMessage, nullptr); // Pošalji svim klijentima

    qDebug() << "Game is starting!";
    // Resetuj brojač za narednu igru
    m_readyCount = 0;
}

void Server::setSettings(NewGameSettings &settings) {
    m_settings = settings;
}

void Server::updateSettings(){
    QJsonObject settingsMessage;
    settingsMessage["type"] = "settings_update";
    settingsMessage["players_per_team"] = m_settings.numOfPlayers();
    settingsMessage["max_goals"] = m_settings.maxGoals();
    settingsMessage["time_limit"] = m_settings.timeLimit();

    broadcast(settingsMessage, nullptr);
}
