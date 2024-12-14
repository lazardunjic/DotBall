#include "game.h"
#include "playernode.h"
#include "player.h"
#include "ballnode.h"
#include <QPixmap>

Game::Game(): QGraphicsView(){

    m_field = new Field();
    setScene(m_field);
    setRenderHint(QPainter::Antialiasing);

    // Vestacki primer za proveru
    Player* player1 = new Player();
    PlayerNode* playerNode1 = new PlayerNode(nullptr, player1, QColor(71, 156, 252), m_field);

    playerNode1->setPos(m_field->width()/4 + playerNode1->rect().width()/2, m_field->height()/2 - playerNode1->rect().height()/2);

    playerNode1->setAllowedArea(m_field->fullField());
    //playerNode1->setDissalowedLine(m_field->middleLine());
    // playerNode1->setDissalowedCircle(m_field->middleCircle());
    playerNode1->setShotCircle(m_field);

    Player* player2 = new Player();
    PlayerNode* playerNode2 = new PlayerNode(nullptr, player2, QColor(255, 78, 78), m_field);

    playerNode2->setPos(3*m_field->width()/4 - 1.5 * playerNode2->rect().width(), m_field->height()/2 - playerNode2->rect().height()/2);

    playerNode2->setAllowedArea(m_field->fullField());
    playerNode2->setDissalowedLine(m_field->middleLine());
    playerNode2->setDissalowedCircle(m_field->middleCircle());
    playerNode2->setShotCircle(m_field);

    m_field->addPlayer(playerNode1);
    m_field->addPlayer(playerNode2);

    playerNode1->setFlag(QGraphicsItem::ItemIsFocusable);
    playerNode1->setFocus();

    setFixedSize(1260, 730);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_ball = new BallNode(nullptr, m_field->width());
    m_ball->setPos(m_field->width()/2 - m_ball->rect().width()/2, m_field->height()/2 - m_ball->rect().height()/2);
    m_field->addItem(m_ball);

    playerNode1->setBall(m_ball);

    m_players.append(playerNode1);
    m_players.append(playerNode2);

    QTimer* m_timer1 = new QTimer();
    m_timer1->setInterval(15);
    m_timer1->start();


    connect(m_timer1, &QTimer::timeout, this, &Game::updateBallPosition);
}

Game::~Game()
{
    delete m_ball;
    delete m_field;
    delete m_teams.first;
    delete m_teams.second;
}

void Game::handleBallPlayerCollision(BallNode* ball, PlayerNode* player) {


    QVector2D BallPlayerVector = ball->center() - player->center();
    float distance = BallPlayerVector.length();
    float minCentersDistance = ball->rect().width()/2 + player->rect().width()/2;

    if (distance <= minCentersDistance) {

        QVector2D BallPlayerVectorNormal = BallPlayerVector.normalized();
        ball->setSpeed(ball->speed() += BallPlayerVectorNormal * QVector2D{1,1} * 1.2);
    }
}

void Game::handlePlayerShot(BallNode* ball, PlayerNode* player) {


    QVector2D BallPlayerVector = ball->center() - player->center();
    float distance = BallPlayerVector.length();
    float minShotBallDistance = ball->rect().width()/2 + player->shotCircle()->rect().width()/2;

    if (distance <= minShotBallDistance) {

        QVector2D BallPlayerVectorNormal = BallPlayerVector.normalized();
        ball->setSpeed(ball->speed() += BallPlayerVectorNormal * QVector2D{1,1} * 1.2 * player->shotFactor());
    }
}

void Game::updateBallPosition(){
    m_ball->move();
    for (PlayerNode* player : m_players) {

        handleBallPlayerCollision(m_ball, player);
        handlePlayerShot(m_ball, player);
    }
}

void Game::beginGame()
{

}

void Game::endGame()
{

};

void Game::setBallHolder(Team *newBallHolder)
{
    m_ballHolder = newBallHolder;
}

void Game::kickOff()
{

}

void Game::keyCallback()
{

}

std::pair<int, int> Game::getCurrentResult()
{
    return std::make_pair(m_teams.first->goalNum(), m_teams.second->goalNum());
}

// bool Game::isGoal()
// {

// }
