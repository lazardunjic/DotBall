#ifndef GAME_H
#define GAME_H

#include <QGraphicsView>
#include "field.h"
#include "newGameSettings.h"
#include <QTimer>
#include "playernode.h"
#include "goalLimit.h"
#include "movingcontrol.h"

enum Goal{
    LEFT_PLAYER_SCORED,
    RIGHT_PLAYER_SCORED,
    NO_GOAL
};

class Game : public QObject
{
    Q_OBJECT
public:
    Game();
    ~Game();

    void beginGame();
    void endGame();
    void kickOff();
    void setMovementLimits(PlayerNode* player);
    void eraseMovementLimits();
    GoalLimit* m_goalLimit;


    Field *field() const;


protected:

    //void closeEvent(QCloseEvent *event) override;
    void playGame();
    bool gameEnded();
    std::pair<int,int> getCurrentResult();
    Goal isGoal();
    void setBeginingPositions();
    //void updateBestPlayers(BestPlayers bp); to implement;

    //void setTimerLabel(QString& time);
private:
    MovingControl* m_control;
    Field* m_field;
    BallNode* m_ball;
    QTimer *m_timer = nullptr;
    NewGameSettings m_settings;
    PlayerNode* playerNode1;
    PlayerNode* playerNode2;
    int m_remainingTime=0;

};

#endif // GAME_H
