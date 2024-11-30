#ifndef TEAM_HPP
#define TEAM_HPP
#include <iostream>
#include <list>
#include "player.h"

class Team{
private:
    std::list<Player> m_players;
    int m_goalNum;

public:
    Team();
    Team(const std::list<Player> &players, int goalNum = 0);
    ~Team();

    void addPlayer(Player player);;
    void scoreChange();;
    void chooseTeam();;

    int goalNum() const;
};

#endif
