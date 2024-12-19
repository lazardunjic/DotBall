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

    void beginGame();
    void endGame();
    void setBallHolder(Team *newBallHolder);
    void kickOff();


protected:
    void closeEvent(QCloseEvent *event) override;
    void playGame();
    bool gameEnded();
    void setBallHolder(const Team &newBallHolder);
    std::pair<int,int> getCurrentResult();
    int isGoal();
    //void updateBestPlayers(BestPlayers bp); to implement;


private:

    Field* m_field;
    BallNode* m_ball;
    QList<PlayerNode*> m_players;
    std::pair<Team*, Team*> m_teams;
    Team* m_ballHolder;

    NewGameSettings m_settings;
};

#endif // GAME_H
