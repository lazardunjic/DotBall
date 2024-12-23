#include "team.h"

void Team::addPlayer(Player* player){
    m_players.push_back(player);
}

void Team::increaseScore(){
    m_goalNum++;
}

void Team::chooseTeam(){}

int Team::getGoalNum() const
{
    return m_goalNum;
}

Team::Team()
{

}

Team::Team(const std::list<Player *> &players, int goalNum) : m_players(players),
    m_goalNum(goalNum)
{}

Team::~Team()
{}

