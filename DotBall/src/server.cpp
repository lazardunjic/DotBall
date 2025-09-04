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
#include <QNetworkInterface>
#include <qpoint.h>
#include <QFile>
#include <QTextStream>
#include <QCoreApplication>
#include <QDir>


Server::Server(QObject *parent)
    : QTcpServer(parent)
{
    m_requiredReadyCount=m_settings.numOfPlayers()-1;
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

    loadLeaderboard();




    QList<QHostAddress> addressList = QNetworkInterface::allAddresses();
    qDebug() << "Server available IP addresses:";
    for (const QHostAddress &address : addressList) {
        if (address.protocol() == QAbstractSocket::IPv4Protocol &&
            address != QHostAddress(QHostAddress::LocalHost)) {
            qDebug() << address.toString();
        }
    }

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

void Server::sendJson(Controller *destination, const QJsonObject &message){
    Q_ASSERT(destination);
    destination->sendJson(message);
}

QSet<int> Server::getClientPressedKeys() const
{
    return clientPressedKeys;
}

void Server::jsonReceived(Controller *sender, const QJsonObject &json) {
    Q_ASSERT(sender);

    QString messageType = json["type"].toString();

    if (messageType == "join_game") {
        QString username = json["username"].toString();
        QString receivedCode = json["code"].toString();
        QJsonObject response;

        if (m_settings.generatedCode() == receivedCode) {
            response["type"] = "join_status";
            response["username"] = username;
            response["status"] = "accepted";
            response["message"] = "Successfully joined the game!";

            QJsonArray redTeamArray;
            QJsonArray blueTeamArray;

            for (const QString &player : m_redTeam) {
                redTeamArray.append(player);
            }

            for (const QString &player : m_blueTeam) {
                blueTeamArray.append(player);
            }

            response["red_team"] = redTeamArray;
            response["blue_team"] = blueTeamArray;

            sender->setUsername(username);
            updateClientSettings();
            notifyPlayerJoined(username);
            emit playerJoined(username);

        } else {
            response["type"] = "join_status";
            response["status"] = "rejected";
            response["message"] = "Invalid game code.";
        }

        sendJson(sender, response);

    }else if(messageType == "leave_notification"){
        QString username = json["username"].toString();
        QString team = json["team"].toString();

        if(team == "red"){
            m_redTeam.removeIf([&username](const QString &player) {  return player == username;  });
        }else if(team == "blue"){
            m_blueTeam.removeIf([&username](const QString &player) {  return player == username;  });
        }

        notifyPlayerLeftGame(username, team);
        emit playerLeftGame(username, team);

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

        if (team == "red" && !redTeam.contains(username)) {
            redTeam.append(username);
        } else if (team == "blue" && !blueTeam.contains(username)) {
            blueTeam.append(username);
        }

        updateLobby(redTeam, blueTeam, "client", sender);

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

        updateLobby(redTeam, blueTeam, "client", sender);

    }else if (messageType == "ready") {
        m_readyCount++;
        //qDebug() << "Ready signal received. Current count:" << m_readyCount;

        if (m_readyCount >= m_requiredReadyCount) {

            startNewGame();
        }

    }else if (messageType == "keys"){
        QJsonArray keysArray = json["keys"].toArray();
        QSet<int> pressedKeys;

        for (auto v : keysArray) {
            if (v.isDouble()) {
                    pressedKeys.insert(v.toInt());
            }
        }

        clientPressedKeys = pressedKeys;
        qDebug() << "pressed keys:" << pressedKeys;
    }
    else if (messageType == "game_over") {
        int redGoals = json["goalsPNR"].toInt();
        int blueGoals = json["goalsPNB"].toInt();

        qDebug() << "Game over! Red:" << redGoals << "Blue:" << blueGoals;

        // Pobednik
        QString winner;
        if (redGoals > blueGoals && !m_redTeam.isEmpty()) {
            winner = m_redTeam.first();  // uzimamo prvog iz tima, možeš menjati logiku
        } else if (blueGoals > redGoals && !m_blueTeam.isEmpty()) {
            winner = m_blueTeam.first();
        }

        if (!winner.isEmpty()) {
            emit logMessage("Winner is " + winner);

            updateLeaderboard(winner);

            QJsonObject msg;
            msg["type"] = "winner";
            msg["username"] = winner;
            broadcast(msg, nullptr);
        }
}
}

void Server::updateLobby(QList<QString> &red, QList<QString> &blue, const QString from, Controller *excludeClient) {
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

    m_redTeam = red;
    m_blueTeam = blue;

    if(from == "host"){
        broadcast(lobbyState, nullptr);

    }else if(from == "client"){
        emit lobbyUpdated(red, blue);
    }
}

void Server::startNewGame() {
    QJsonObject startMessage;
    startMessage["type"] = "start_game";
    startMessage["message"] = "Game is starting!";
    broadcast(startMessage, nullptr);

    qDebug() << "Game is starting!";
    m_readyCount = 0;
}

void Server::setSettings(NewGameSettings &settings) {
    m_settings = settings;
}

void Server::updateClientSettings(){
    QJsonObject settingsMessage;
    settingsMessage["type"] = "settings_update";
    settingsMessage["players_per_team"] = m_settings.numOfPlayers();
   // if(m_settings.getMode()->getModeInfo() == "Timer Mode"){
     //   settingsMessage["mode"] = "time";
    //     settingsMessage["limit"] = m_settings.timeLimit();
    // }else{
    //     settingsMessage["mode"] = "goals";
    //     settingsMessage["limit"] = m_settings.maxGoals();
    // }

    broadcast(settingsMessage, nullptr);
}

void Server::notifyPlayerJoined(const QString &username){
    QJsonObject msg;
    msg["type"] = "join_notification";
    msg["message"] = "Player " + username + " joined game!";
    broadcast(msg, nullptr);
}

void Server::notifyPlayerLeftGame(const QString &username, const QString &team) {
    QJsonObject msg;
    msg["type"] = "leave_game";
    msg["username"] = username;
    if(team != "")
        msg["team"] = team;
    else
        msg["team"] = "not_selected";

    broadcast(msg, nullptr);
}

void Server::sendPositions(QPointF posPN1, QPointF posPN2, QPointF posBall)
{
    QJsonObject json;
    json["type"] = "positions";

    QJsonObject player1;
    player1["x"] = posPN1.x();
    player1["y"] = posPN1.y();

    QJsonObject player2;
    player2["x"] = posPN2.x();
    player2["y"] = posPN2.y();

    QJsonObject ball;
    ball["x"] = posBall.x();
    ball["y"] = posBall.y();

    json["player1"] = player1;
    json["player2"] = player2;
    json["ball"] = ball;

    broadcast(json, nullptr);
}

void Server::sendScoreTime(int goalsPN1, int goalsPN2, int timeLeft)
{
    QJsonObject json;
    json["type"] = "scoretime";

    QJsonObject score;
    score["goalsPN1"] = goalsPN1;
    score["goalsPN2"] = goalsPN2;

    json["score"] = score;
    json["timeLeft"] = timeLeft;

    broadcast(json, nullptr);
}

void Server::gameReady()
{
    QJsonObject json;
    json["type"] = "ready";
    json["flag"] = "true";
    broadcast(json, nullptr);
}

void Server::sendGameOver(int goalsPNR, int goalsPNB)
{
    QJsonObject json;
    json["type"] = "game_over";
    json["goalsPNR"] = goalsPNR;
    json["goalsPNB"] = goalsPNB;
    broadcast(json, nullptr);
}
void Server::loadLeaderboard()

{
    currentDir = QDir::currentPath();


    QString leaderboardFile = currentDir + "/../../leaderBoard.txt";;

    QFile file(leaderboardFile);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        qDebug() << "Failed to open leaderboard file for reading:" << file.errorString();
        return; // fajl ne postoji, krenemo prazno
    }

    m_leaderboard.clear();
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(",");
        if (parts.size() == 2) {
            QString username = parts[0];
            int wins = parts[1].toInt();
            m_leaderboard.append(qMakePair(username, wins));
        }
    }
    file.close();
}


void Server::saveLeaderboard()
{
    currentDir = QDir::currentPath();
    qDebug() << currentDir;




QString leaderboardFile = currentDir + "/../../leaderBoard.txt";;
    QFile file(leaderboardFile);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)){

        qDebug() << "Ne mogu da otvorim fajl za pisanje:" << file.errorString();
        return;
    }
qDebug() << "Sacuvano, broj igraca:" << m_leaderboard.size();    QTextStream out(&file);
    for (const auto &player : m_leaderboard) {
        out << player.first << "," << player.second << "\n";
    }
    qDebug() << "Putanja do fajla:" << leaderboardFile;

    file.close();
}

void Server::updateLeaderboard(const QString &winner)
{

        qDebug() << "Pozvan updateLeaderboard sa pobednikom:" ;
    if (winner.isEmpty())
        return;

    bool found = false;
    for (auto &player : m_leaderboard) {
        if (player.first == winner) {
            player.second += 1;
            found = true;
            break;
        }
    }

    if (!found) {
        m_leaderboard.append(qMakePair(winner, 1));
    }

    // Sortiraj opadajuće po broju pobeda
    std::sort(m_leaderboard.begin(), m_leaderboard.end(),
              [](const QPair<QString,int> &a, const QPair<QString,int> &b){ return a.second > b.second; });
    qDebug() << "Nakon update-a, m_leaderboard size:" << m_leaderboard.size();

    saveLeaderboard(); // trajno čuvanje

    qDebug() << "Server::updateLeaderboard called with winner:" << winner;
    emit leaderboardUpdated(m_leaderboard);
    qDebug() << "Signal leaderboardUpdated emitted!";
}

