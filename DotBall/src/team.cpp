#include "team.h"
#include <iostream>

void Team::addPlayer(Player player){
    m_players.push_back(player);
}

void Team::scoreChange(){}

void Team::chooseTeam(){}

int Team::goalNum() const
{
    return m_goalNum;
}

Team::Team()
{

}

Team::Team(const std::list<Player> &players, int goalNum) : m_players(players),
    m_goalNum(goalNum)
{}

Team::~Team()
{}
