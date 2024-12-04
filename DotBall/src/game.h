#ifndef GAME_H
#define GAME_H

#include <QGraphicsView>
#include "field.h"
#include "ball.h"
#include "team.h"

class Game : public QGraphicsView
{
public:
    Game();
    ~Game();

    void beginGame();
    void endGame();
    void setBallHolder(Team *newBallHolder);
    void kickOff();
    void keyCallback();
    std::pair<int,int> getCurrentResult();
    bool isGoal();
    //void updateBestPlayers(BestPlayers bp); to implement;


private:
    //available players mislim da ne treba ovde da bude kao ni chooseTeam(), takodje i addPlayer()
    Field* m_field;
    Ball* m_ball;
    std::pair<Team*, Team*> m_teams;
    Team* m_ballHolder;
    //NewGameSettings m_settings; to implement

};

#endif // GAME_H
