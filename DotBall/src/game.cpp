#include "game.h"
#include "playernode.h"
#include "player.h"
#include "ballnode.h"
#include <QPixmap>
#include <QTimer>
#include <QDebug>

Game::Game(): QGraphicsView(){

    m_field = new Field();
    setScene(m_field);
    setRenderHint(QPainter::Antialiasing);

    m_ball = new BallNode(nullptr, m_field->width(), m_field->fullField(), m_field->goalPosts());
    m_ball->setPos(m_field->width()/2 - m_ball->rect().width()/2, m_field->height()/2 - m_ball->rect().height()/2);
    m_field->addItem(m_ball);

    // Vestacki primer za proveru
    Player* player1 = new Player();
    PlayerNode* playerNode1 = new PlayerNode(nullptr, player1, QColor(71, 156, 252), m_field);

    playerNode1->setPos(m_field->width()/4 - playerNode1->rect().width()/2, m_field->height()/2 - playerNode1->rect().height()/2);

    playerNode1->setAllowedArea(m_field->fullField());
    //playerNode1->setDissalowedLine(m_field->middleLine());
    //playerNode1->setDissalowedCircle(m_field->middleCircle());
    playerNode1->setShotCircle(m_field);

    Player* player2 = new Player();
    PlayerNode* playerNode2 = new PlayerNode(nullptr, player2, QColor(255, 78, 78), m_field);

    std::list<Player*> team1 = {player1};
    std::list<Player*> team2 = {player2};
    m_teams.first = new Team(team1);
    m_teams.second = new Team(team2);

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

    m_players.append(playerNode1);
    m_players.append(playerNode2);
    //ovde se zavrsava primer

    playerNode1->setBall(m_ball);

    m_timer = new QTimer();
    m_timer->setInterval(15);
    m_timer->start();

    connect(m_timer, &QTimer::timeout, this, &Game::playGame);

}

Game::~Game()
{
    delete m_ball;
    delete m_field;
    delete m_teams.first;
    delete m_teams.second;
}




void Game::playGame()
{


        if(isGoal() == FIRST_TEAM_SCORED){
            static bool procesingFirstTeamGoal = false;
            if(!procesingFirstTeamGoal){
                procesingFirstTeamGoal = true;
                m_ball->setSlowDownFactor(0.86);


                QTimer::singleShot(1000, this, [this](){
                    m_ball->setSlowDownFactor(0.99);
                    setBeginingPositions();
                    m_teams.first->increaseScore();
                    procesingFirstTeamGoal = false;
                    setBallHolder(m_teams.second);
                });
            }
            qDebug() << "Gool prvi tim";
        }
        else if(isGoal() == SECOND_TEAM_SCORED){
            static bool procesingSecondTeamGoal = false;
            m_ball->setSlowDownFactor(0.86);

            if(!procesingSecondTeamGoal){
                procesingSecondTeamGoal = true;

                QTimer::singleShot(1000, this, [this](){
                    m_ball->setSlowDownFactor(0.99);
                    setBeginingPositions();
                    m_teams.second->increaseScore();
                    procesingSecondTeamGoal = false;
                    setBallHolder(m_teams.first);
                });
            }
            qDebug() << "Gool drugi tim";
        }
        else{
            qDebug() << m_teams.first->getGoalNum() << " : " << m_teams.second->getGoalNum();
            qDebug() << "No goal";
        }


}

bool Game::gameEnded()
{
    Mode* mode = m_settings.getMode();

    if(mode){
        return mode->isGameOver();
    }

    return false;
};

void Game::setBallHolder(Team *newBallHolder)
{
    m_ballHolder = newBallHolder;
}

Goal Game::isGoal()
{
    if(m_ball->collidesWithItem(m_field->goalLeft(), Qt::ContainsItemShape)){
        return SECOND_TEAM_SCORED;
    }
    else if(m_ball->collidesWithItem(m_field->goalRight(), Qt::ContainsItemShape)){
        return FIRST_TEAM_SCORED;
    }else{
        return NO_GOAL;
    }
}

void Game::setBeginingPositions()
{
    m_ball->setPos(m_field->width()/2 - m_ball->rect().width()/2, m_field->height()/2 - m_ball->rect().height()/2);
    m_ball->setSpeed({0,0});
}

std::pair<int, int> Game::getCurrentResult()
{
    return std::make_pair(m_teams.first->getGoalNum(), m_teams.second->getGoalNum());
}

void Game::closeEvent(QCloseEvent *event)
{
    delete this;

    event->accept();
}

