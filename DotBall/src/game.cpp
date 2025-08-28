#include "game.h"
#include "playernode.h"
#include "player.h"
#include "ballnode.h"
#include "newGameSettings.h"
#include <QPixmap>
#include <QTimer>
#include <QDebug>
#include "goallimit.h"

Game::Game(NewGameSettings* settings, bool isServer, bool isHostRed, Server* server, Client* client)
    : m_settings(settings)
    , m_server(server)
    , m_client(client)

{
    connect(m_client, &Client::updatePositions, this, &Game::updatePositions);

    qDebug() << isHostRed;
    m_isServer = isServer;

    m_field = new Field();


    m_ball = new BallNode(nullptr, isServer, m_field->width(), m_field->fullField(), m_field->goalPosts());
    m_ball->setPos(m_field->width()/2 - m_ball->rect().width()/2, m_field->height()/2 - m_ball->rect().height()/2);
    m_field->addItem(m_ball);

    // Vestacki primer za proveru
    Player* player1 = new Player();
    Player* player2 = new Player();

    playerNode1 = new PlayerNode(nullptr, isServer, player1, QColor(71, 156, 252), m_field->playerWidth(),
                                             m_field->playerHeight(), m_field->fullField(), m_ball); // plavi

    playerNode2 = new PlayerNode(nullptr, isServer, player2, QColor(255, 78, 78), m_field->playerWidth(),
                                             m_field->playerHeight(), m_field->fullField(), m_ball); // crveni

    playerNode1->setPos(m_field->firstPlayerStartingPos());
    playerNode2->setPos(m_field->secondPlayerStartingPos());

    playerNode1->setShotCircle(m_field);
    playerNode2->setShotCircle(m_field);

    m_field->addPlayer(playerNode1);
    m_field->addPlayer(playerNode2);

    // playerNode1->setFlag(QGraphicsItem::ItemIsFocusable);
    // playerNode2->setFlag(QGraphicsItem::ItemIsFocusable);

    // playerNode1->setFocus();
    qDebug() << isServer << " " << isHostRed;
    if(isServer){
        if(isHostRed){
            m_control = new MovingControl(nullptr, playerNode2->pressedKeys());
            clientNode = playerNode1;

        }else{
            m_control = new MovingControl(nullptr, playerNode1->pressedKeys());
            clientNode = playerNode2;

        }
    }else{
        if(isHostRed){
            m_control = new MovingControl(nullptr, playerNode1->pressedKeys());
            clientNode = playerNode1;
        }else{
            m_control = new MovingControl(nullptr, playerNode2->pressedKeys());
            clientNode = playerNode2;
        }
    }
    m_field->addItem(m_control);

    m_control->setFlag(QGraphicsItem::ItemIsFocusable);
    m_control->setFocus();




    //ovde se zavrsava primer


    // primer za vreme
    // m_settings.setTimerMode(20);
    // if (auto timerMode = dynamic_cast<Timer*>(m_settings.getMode())) {
    //     timerMode->start();  // Pokreće tajmer
    // }

    //primer za golove

    // m_goalLimit = new GoalLimit(1);

    // m_goalLimit->playerNode1 = playerNode1;
    // m_goalLimit->playerNode2 = playerNode2;


    // m_settings.setGoalLimitMode(1);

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

        // if (!m_timer->isActive() && m_remainingTime > 0) {
        //     m_timer->start(m_remainingTime);
        //    // qDebug() << "Tajmer nastavlja sa preostalim vremenom: " << m_remainingTime;
        //     m_remainingTime = 0; // Resetuj preostalo vreme
        // }

    }
}




void Game::playGame()
{
    if(m_isServer){
        clientNode->setPressedKeys(m_server->getClientPressedKeys());
        m_server->sendPositions(playerNode1->pos(), playerNode2->pos(), m_ball->pos());
        if(isGoal() == LEFT_PLAYER_SCORED){
            static bool procesingLeftPlayerGoal = false;
            if(!procesingLeftPlayerGoal){
                procesingLeftPlayerGoal = true;
                m_ball->setSlowDownFactor(0.86);

                // if (m_timer->isActive()) {
                //     m_remainingTime = m_timer->remainingTime();
                //     m_timer->stop();
                // //    qDebug() << "Tajmer pauziran, preostalo vreme: " << m_remainingTime;
                // }


                QTimer::singleShot(1000, this, [this](){

                    playerNode1->processGoal();
                    //m_goalLimit->incrementGoals(playerNode1);
                    setBeginingPositions();
                    procesingLeftPlayerGoal = false;

                    setMovementLimits(playerNode1);
                });
            }

        }
        else if(isGoal() == RIGHT_PLAYER_SCORED){
            static bool procesingRightPlayerGoal = false;



            if(!procesingRightPlayerGoal){
                procesingRightPlayerGoal = true;
                m_ball->setSlowDownFactor(0.86);


                // if (m_timer->isActive()) {
                //     m_remainingTime = m_timer->remainingTime();
                //     m_timer->stop();
                //     //qDebug() << "Tajmer pauziran, preostalo vreme: " << m_remainingTime;
                // }


                QTimer::singleShot(1000, this, [this](){

                    playerNode2->processGoal();
                    //m_goalLimit->incrementGoals(playerNode2);
                    setBeginingPositions();
                    procesingRightPlayerGoal = false;

                    setMovementLimits(playerNode2);
                });

            }
        }
        else{
            QString newScore = QString::number(playerNode1->goalNum()) + " : " + QString::number(playerNode2->goalNum());
            m_field->setScoreText(newScore);

            if (auto goalLimitMode = dynamic_cast<GoalLimitMode*>(m_settings->getMode())) {
                if (goalLimitMode->isGameOver(*this) && !m_gameOverHandled){
                    m_gameOverHandled = true;
                    emit gameOver();
                    endGame();
                }
            }

        }

        if(playerNode1->getDissalowedLine() != nullptr || playerNode1->getDissalowedCircle() != nullptr
            || playerNode2->getDissalowedLine() != nullptr || playerNode2->getDissalowedCircle() != nullptr)
        {


            eraseMovementLimits();
        }
    }else{
        //qDebug() << clientNode->pressedKeys();
        m_client->sendPressedKeys(clientNode->pressedKeys());
    }

        // if (gameEnded()) {
        //     qDebug() << "Game Over!";
        //     m_timer->stop();  // Zaustavi igru
        //     return;
        // }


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
    playerNode1->setPos(m_field->firstPlayerStartingPos());
    playerNode2->setPos(m_field->secondPlayerStartingPos());
}

void Game::updatePositions(QPointF posPN1, QPointF posPN2, QPointF posBall)
{
    playerNode1->setPos(posPN1);
    playerNode1->moveShotCircle();
    playerNode2->setPos(posPN2);
    playerNode2->moveShotCircle();
    m_ball->setPos(posBall);
}

PlayerNode *Game::getPlayerNode2() const
{
    return playerNode2;
}

PlayerNode *Game::getPlayerNode1() const
{
    return playerNode1;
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
    return std::make_pair(playerNode1->goalNum(),playerNode2->goalNum());
}

// void Game::closeEvent(QCloseEvent *event)
// {
//     delete this;

//     event->accept();
// }

