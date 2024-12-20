#ifndef GAME_H
#define GAME_H

#include "ball.h"
#include "team.h"
#include "newGameSettings.h"

class Game
{
public:
    Game(Ball & ball, std::pair<Team,Team> & teams);//NewGameSettings settings);
    ~Game();

    void playGame();
    bool gameEnded();
    void setBallHolder(const Team &newBallHolder);
    std::pair<int,int> getCurrentResult();
    int isGoal();
    //void updateBestPlayers(BestPlayers bp); to implement;


private:
    //available players mislim da ne treba ovde da bude kao ni chooseTeam(), takodje i addPlayer()

    Ball& m_ball;
    std::pair<Team, Team>& m_teams;
    Team ballHolder;
    NewGameSettings m_settings;
};

#endif // GAME_H
