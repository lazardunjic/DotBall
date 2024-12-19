#include "game.h"
#include "playernode.h"
#include "player.h"
#include "ballnode.h"
#include <QPixmap>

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

}

Game::~Game()
{
    delete m_ball;
    delete m_field;
    delete m_teams.first;
    delete m_teams.second;
}


<<<<<<< .merge_file_FSMynv

void Game::beginGame()
=======
void Game::playGame()
>>>>>>> .merge_file_IYbira
{
    while(!gameEnded()){

        if(isGoal() == -1){
            m_teams.first.increaseScore();
            if(gameEnded()){
                break;
            }
        }
        else if(isGoal() == 1){
            m_teams.second.increaseScore();
            if(gameEnded()){
                break;
            }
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

std::pair<int, int> Game::getCurrentResult()
{
    return std::make_pair(m_teams.first.getGoalNum(), m_teams.second.getGoalNum());
}

<<<<<<< .merge_file_FSMynv
=======
int Game::isGoal()//vraca -1 ako je gol postigao 1 tim, 1 ako je gol postigao tim 2 a 0 inace
{
>>>>>>> .merge_file_IYbira

std::pair<int, int> Game::getCurrentResult()
{
    return std::make_pair(m_teams.first->goalNum(), m_teams.second->goalNum());
}
<<<<<<< .merge_file_FSMynv

void Game::closeEvent(QCloseEvent *event)
{
    delete this;

    event->accept();
}

// bool Game::isGoal()
// {

// }
=======
>>>>>>> .merge_file_IYbira
