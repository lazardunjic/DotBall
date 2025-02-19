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
    Player* player2 = new Player();


    std::list<Player*> team1 = {player1};
    std::list<Player*> team2 = {player2};
    m_teams.first = new Team(team1, QColor(71, 156, 252));
    m_teams.second = new Team(team2, QColor(255, 78, 78));

    m_teams.first->generateNodes(m_field, m_ball);
    m_teams.second->generateNodes(m_field, m_ball);

    m_teams.first->setStartingPos(m_field->firstTeamStartingPos());
    m_teams.second->setStartingPos(m_field->secondTeamStartingPos());

    m_teams.first->generateShootCircles(m_field);
    m_teams.second->generateShootCircles(m_field);

    addPlayers();


    PlayerNode* player = m_teams.first->player();
    PlayerNode* player2_ = m_teams.second->player();

    m_field->addPlayer(player);
    m_field->addPlayer(player2_);

    player->setFlag(QGraphicsItem::ItemIsFocusable);
    player->setFocus();

    setFixedSize(1260, 730);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);


    //ovde se zavrsava primer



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
                for(auto player : m_teams.first->playerNodes()){
                    player->setDissalowedLine(m_field->middleLine());
                    player->setDissalowedCircle(m_field->middleCircle());
                }
                });
            }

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
                for(auto player : m_teams.second->playerNodes()){
                    player->setDissalowedLine(m_field->middleLine());
                    player->setDissalowedCircle(m_field->middleCircle());
                }
                });

            }
        }
        else{
            QString newScore = QString::number(m_teams.first->getGoalNum()) + " : " + QString::number(m_teams.second->getGoalNum());
            m_field->setScoreText(newScore);
        }

        if(m_ball->speed().x() != 0 || m_ball->speed().y() != 0){
            for(auto player : m_field->players()){
                player->setDissalowedLine(nullptr);
                player->setDissalowedCircle(nullptr);
            }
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
    m_teams.first->setStartingPos(m_field->firstTeamStartingPos());
    m_teams.second->setStartingPos(m_field->secondTeamStartingPos());
}

void Game::addPlayers()
{
    for(auto player : m_teams.first->playerNodes()){
        m_field->addItem(player);
    }
    for(auto player : m_teams.second->playerNodes()){
        m_field->addItem(player);
    }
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

