#ifndef GAME_H
#define GAME_H

#include <QGraphicsView>
#include "field.h"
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
    void handleBallPlayerCollision(BallNode *ball, PlayerNode *player);
    void handlePlayerShot(BallNode *ball, PlayerNode *player);


private slots:
    void updateBallPosition();
private:

    Field* m_field;
    BallNode* m_ball;
    QList<PlayerNode*> m_players;
    std::pair<Team*, Team*> m_teams;
    Team* m_ballHolder;
    //NewGameSettings m_settings; to implement

};

#endif // GAME_H
