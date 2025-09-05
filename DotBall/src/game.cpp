#include "game.h"
#include "playernode.h"
#include "player.h"
#include "ballnode.h"
#include "newGameSettings.h"
#include <QPixmap>
#include <QTimer>
#include <QDebug>
#include "goallimit.h"
#include "timermode.h"
#include "lobbywindow.h"

Game::Game(NewGameSettings* settings, bool isServer, bool isHostRed, Server* server, Client* client,const QString &redPlayerUsername,const QString &bluePlayerUsername)
    : m_settings(settings)
    , m_server(server)
    , m_client(client)
    , m_redPlayerUsername(redPlayerUsername)
    , m_bluePlayerUsername(bluePlayerUsername)

{
    connect(m_server, &Server::unfreezeGame, this, &Game::unfreezeGame);
    connect(m_client, &Client::unfreezeGame, this, &Game::unfreezeGame);
    connect(m_client, &Client::updatePositions, this, &Game::updatePositions);
    connect(m_client, &Client::updateScoreTime, this, &Game::updateScoreTime);
    connect(m_client, &Client::clientGameOver, this, &Game::gameOver);

    m_isServer = isServer;

    m_field = new Field();

    m_ball = new BallNode(nullptr, isServer, m_field->width(), m_field->fullField(), m_field->goalPosts());
    m_ball->setPos(m_field->width()/2 - m_ball->rect().width()/2, m_field->height()/2 - m_ball->rect().height()/2);
    m_field->addItem(m_ball);

    Player* player1 = new Player();
    Player* player2 = new Player();

    m_bluePlayerNode = new PlayerNode(nullptr, isServer, player1, QColor(71, 156, 252), m_field->playerWidth(),
                                             m_field->playerHeight(), m_field->fullField(), m_ball); // plavi

    m_redPlayerNode = new PlayerNode(nullptr, isServer, player2, QColor(255, 78, 78), m_field->playerWidth(),
                                             m_field->playerHeight(), m_field->fullField(), m_ball); // crveni

    m_bluePlayerNode->setPos(m_field->firstPlayerStartingPos());
    m_redPlayerNode->setPos(m_field->secondPlayerStartingPos());

    m_bluePlayerNode->setShotCircle(m_field);
    m_redPlayerNode->setShotCircle(m_field);

    m_field->addPlayer(m_bluePlayerNode);
    m_field->addPlayer(m_redPlayerNode);







    if(isServer){
        if(isHostRed){
            m_control = new MovingControl(nullptr, m_redPlayerNode->pressedKeys());
            m_clientNode = m_bluePlayerNode;

        }else{
            m_control = new MovingControl(nullptr, m_bluePlayerNode->pressedKeys());
            m_clientNode = m_redPlayerNode;

        }
    }else{
        if(isHostRed){
            m_control = new MovingControl(nullptr, m_bluePlayerNode->pressedKeys());
            m_clientNode = m_bluePlayerNode;
        }else{
            m_control = new MovingControl(nullptr, m_redPlayerNode->pressedKeys());
            m_clientNode = m_redPlayerNode;
        }
    }

    m_field->addItem(m_control);

    m_control->setFlag(QGraphicsItem::ItemIsFocusable);
    m_control->setFocus();

    if (auto timerMode = dynamic_cast<TimerMode*>(m_settings->getMode())) {
        connect(timerMode, &TimerMode::timeOver, this, &Game::onTimeOver);
    }

    m_timer = new QTimer();
    m_timer->setInterval(15);

    m_timer->start();

    m_field->connect(m_timer, &QTimer::timeout, this, &Game::playGame);
}

Game::~Game()
{
    delete m_ball;
    delete m_field;
    delete m_timer;
}

void Game::endGame()
{
    m_timer->stop();

    if(m_isServer){
         m_server->sendGameOver(m_redPlayerNode->goalNum(), m_bluePlayerNode->goalNum());
        emit gameOver(m_redPlayerNode->goalNum(), m_bluePlayerNode->goalNum());

         QString winner;
         if (m_redPlayerNode->goalNum() > m_bluePlayerNode->goalNum()) {
             winner = m_redPlayerUsername;
         } else if (m_bluePlayerNode->goalNum() > m_redPlayerNode->goalNum()) {
             winner = m_bluePlayerUsername;
         } else {
             winner = "";
         }


         if (!winner.isEmpty() && winner != "") {
            emit winnerDecided(winner);
         }
    }
}

void Game::setMovementLimits(PlayerNode *player)
{
    player->setDissalowedLine(m_field->middleLine());
    player->setDissalowedCircle(m_field->middleCircle());
}

void Game::eraseMovementLimits()
{
    if(m_ball->speed().x() != 0 || m_ball->speed().y() != 0){
        for(auto player : m_field->players()){
            player->setDissalowedLine(nullptr);
            player->setDissalowedCircle(nullptr);
        }

        if (auto timerMode = dynamic_cast<TimerMode*>(m_settings->getMode())) {
            timerMode->start();
        }

    }
}




void Game::playGame()
{
    if(m_isServer){
        m_clientNode->setPressedKeys(m_server->getClientPressedKeys());
        m_server->sendPositions(m_bluePlayerNode->pos(), m_redPlayerNode->pos(), m_ball->pos(), m_bluePlayerNode->shotCirclePenWidth(), m_redPlayerNode->shotCirclePenWidth());


        int time ;
        if (auto timerMode = dynamic_cast<TimerMode*>(m_settings->getMode())) {
            time = timerMode->getTime();
        }
        else{
            time = 0;
        }

        m_server->sendScoreTime(m_bluePlayerNode->goalNum(),m_redPlayerNode->goalNum(),time);


        if(isGoal() == LEFT_PLAYER_SCORED){
            static bool procesingLeftPlayerGoal = false;
            if(!procesingLeftPlayerGoal){
                procesingLeftPlayerGoal = true;
                m_ball->setSlowDownFactor(0.86);


                QTimer::singleShot(1000, this, [this](){

                    m_bluePlayerNode->processGoal();
                    if (auto timerMode = dynamic_cast<TimerMode*>(m_settings->getMode())) {
                        timerMode->pause();
                    }
                    setBeginingPositions();
                    procesingLeftPlayerGoal = false;

                    setMovementLimits(m_bluePlayerNode);
                });
            }

        }
        else if(isGoal() == RIGHT_PLAYER_SCORED){
            static bool procesingRightPlayerGoal = false;



            if(!procesingRightPlayerGoal){
                procesingRightPlayerGoal = true;
                m_ball->setSlowDownFactor(0.86);


                QTimer::singleShot(1000, this, [this](){

                    m_redPlayerNode->processGoal();
                    if (auto timerMode = dynamic_cast<TimerMode*>(m_settings->getMode())) {
                        timerMode->pause();
                    }
                    setBeginingPositions();
                    procesingRightPlayerGoal = false;

                    setMovementLimits(m_redPlayerNode);
                });

            }
        }
        else{

            QString newScore = QString::number(m_bluePlayerNode->goalNum()) + " : " + QString::number(m_redPlayerNode->goalNum());
            m_field->setScoreText(newScore);

            if (auto goalLimitMode = dynamic_cast<GoalLimitMode*>(m_settings->getMode())) {
                if (goalLimitMode->isGameOver(*this) && !m_gameOverHandled){
                    m_gameOverHandled = true;
                    endGame();
                }
            }

        }

        if(!m_gameStarted){
            if (auto timerMode = dynamic_cast<TimerMode*>(m_settings->getMode())) {
                m_field->setTimerText(QString::asprintf("%02d:%02d", timerMode->getTime() / 60, timerMode->getTime() % 60));
                timerMode->pause();
            }
            startGame();
        }


        if(m_bluePlayerNode->getDissalowedLine() != nullptr || m_bluePlayerNode->getDissalowedCircle() != nullptr
            || m_redPlayerNode->getDissalowedLine() != nullptr || m_redPlayerNode->getDissalowedCircle() != nullptr)
        {


            eraseMovementLimits();
        }
    }else{
        m_client->sendPressedKeys(m_clientNode->pressedKeys());
    }

}

bool Game::gameEnded()
{
    return m_settings->getMode()->isGameOver(*this);
}



Goal Game::isGoal()
{
    if(m_ball->collidesWithItem(m_field->goalLeft(), Qt::ContainsItemShape)){
        return RIGHT_PLAYER_SCORED;
    }
    else if(m_ball->collidesWithItem(m_field->goalRight(), Qt::ContainsItemShape)){
        return LEFT_PLAYER_SCORED;
    }else{
        return NO_GOAL;
    }
}

void Game::setBeginingPositions()
{
    m_ball->setPos(m_field->width()/2 - m_ball->rect().width()/2, m_field->height()/2 - m_ball->rect().height()/2);
    m_ball->setSpeed({0,0});
    m_bluePlayerNode->setPos(m_field->firstPlayerStartingPos());
    m_redPlayerNode->setPos(m_field->secondPlayerStartingPos());
}

void Game::unfreezeGame(float factor, bool timerFlag)
{
    if(m_isServer){
        m_redPlayerNode->setMoveFactor(factor);
        m_bluePlayerNode->setMoveFactor(factor);
        m_timerFlag = timerFlag;
    }else{
        m_redPlayerNode->setMoveFactor(factor);
        m_bluePlayerNode->setMoveFactor(factor);
        m_timerFlag = timerFlag;
    }
    //OVDE RESETUJ TAJMER
}

void Game::updatePositions(QPointF posPN1, QPointF posPN2, QPointF posBall, int blueShootCircle, int redShootCircle)
{
    m_bluePlayerNode->setPos(posPN1);
    m_bluePlayerNode->processShotCircle(blueShootCircle);
    m_redPlayerNode->setPos(posPN2);
    m_redPlayerNode->processShotCircle(redShootCircle);
    m_ball->setPos(posBall);
}

void Game::updateScoreTime(int goalsPN1, int goalsPN2, int timeLeft)
{

    m_field->setScoreText(QString::number(goalsPN1) + " : " + QString::number(goalsPN2));
    if(timeLeft != 0){
        m_field->setTimerText(QString::asprintf("%02d:%02d", timeLeft / 60, timeLeft % 60));
    }else{
        m_field->setTimerText(QString::asprintf("13:12"));

    }
}

void Game::startGame()
{

    if(m_ball->speed().x() != 0 || m_ball->speed().y() != 0){
        m_gameStarted = true;
        if (auto timerMode = dynamic_cast<TimerMode*>(m_settings->getMode())) {
            timerMode->start();
        }

    }
}

void Game::onGameOver(int goalsPNR, int goalsPNB)
{


    emit gameOver(goalsPNR, goalsPNB);
}
void Game::onTimeOver()
{
    if (m_isServer && !m_gameOverHandled) {
        m_gameOverHandled = true;
        endGame();
    }
}


PlayerNode *Game::getRedPlayerNode() const
{
    return m_redPlayerNode;
}

PlayerNode *Game::getBluePlayerNode() const
{
    return m_bluePlayerNode;
}


NewGameSettings* Game::settings() const
{
    return m_settings;
}

int Game::getElapsedTime() const
{
    //TO DO
    return 1;
}



Field *Game::field() const
{
    return m_field;
}




std::pair<int, int> Game::getCurrentResult()
{
    return std::make_pair(m_bluePlayerNode->goalNum(),m_redPlayerNode->goalNum());
}

