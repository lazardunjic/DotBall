#ifndef TEAM_HPP
#define TEAM_HPP
#include <iostream>
#include <list>
#include "playernode.h"
#include "player.h"
#include "field.h"


class Team{
private:
    std::list<Player*> m_players;
    QList<PlayerNode*> m_playerNodes;
    QColor m_color;
    int m_goalNum = 0;

public:
    Team();
    Team(const std::list<Player *> &players, QColor = {0,0,0});


    ~Team();

    void addPlayer(Player* player);
    void increaseScore();
    void chooseTeam();
    void generateNodes(Field* field, BallNode* ball);
    void setStartingPos(QList<QPointF> positions);
    PlayerNode* player();
    void generateShootCircles(Field* field);
    int getGoalNum() const;
    QList<PlayerNode *> playerNodes() const;
};

#endif
