#ifndef GAME_H
#define GAME_H

#include <QGraphicsView>
#include "field.h"
#include "team.h"
#include "newGameSettings.h"
#include <QTimer>

enum Goal{
    FIRST_TEAM_SCORED,
    SECOND_TEAM_SCORED,
    NO_GOAL
};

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
    Goal isGoal();
    void setBeginingPositions();
    //void updateBestPlayers(BestPlayers bp); to implement;

    //void setTimerLabel(QString& time);
private:

    Field* m_field;
    BallNode* m_ball;
    QTimer *m_timer = nullptr;
    NewGameSettings m_settings;
    PlayerNode* playerNode1;
    PlayerNode* playerNode2;

};

#endif // GAME_H
