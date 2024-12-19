#ifndef GAME_H
#define GAME_H

#include <QGraphicsView>
#include "field.h"
#include "team.h"
#include "newGameSettings.h"

class Game : public QGraphicsView
{
public:
    Game();
    ~Game();

<<<<<<< .merge_file_if3VKK
    void beginGame();
    void endGame();
    void setBallHolder(Team *newBallHolder);
    void kickOff();
    std::pair<int,int> getCurrentResult();
    bool isGoal();

protected:
    void closeEvent(QCloseEvent *event) override;
=======
    void playGame();
    bool gameEnded();
    void setBallHolder(const Team &newBallHolder);
    std::pair<int,int> getCurrentResult();
    int isGoal();
    //void updateBestPlayers(BestPlayers bp); to implement;
>>>>>>> .merge_file_8ArmAy


private:

<<<<<<< .merge_file_if3VKK
    Field* m_field;
    BallNode* m_ball;
    QList<PlayerNode*> m_players;
    std::pair<Team*, Team*> m_teams;
    Team* m_ballHolder;
    //NewGameSettings m_settings; to implement

=======
    Ball& m_ball;
    std::pair<Team, Team>& m_teams;
    Team ballHolder;
    NewGameSettings m_settings;
>>>>>>> .merge_file_8ArmAy
};

#endif // GAME_H
