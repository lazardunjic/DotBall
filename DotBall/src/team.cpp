#include "team.h"

void Team::addPlayer(Player* player){
    m_players.push_back(player);
}

void Team::increaseScore(){
    m_goalNum++;
}

void Team::chooseTeam(){}



PlayerNode *Team::player()
{
   return m_playerNodes[0];
}


int Team::getGoalNum() const
{
    return m_goalNum;
}

QList<PlayerNode *> Team::playerNodes() const
{
    return m_playerNodes;
}

Team::Team()
{

}

Team::Team(const std::list<Player *> &players, QColor color) : m_players(players), m_color(color)
{}

Team::~Team()
{}

