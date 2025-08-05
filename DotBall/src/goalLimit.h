#ifndef GOALLIMIT_H
#define GOALLIMIT_H

#include "mode.h"
#include "playernode.h"

class GoalLimit : public Mode
{
    Q_OBJECT

private:
    int m_goalLimit;
    int m_leftPlayerGoals;
    int m_rightPlayerGoals;




public:
    explicit GoalLimit(int g,QObject* parent = nullptr);
    bool isGameOver() const override;
    QString getModeInfo() const override;
    void setParameters(int param) override; // Postavljanje broja golova
    void incrementGoals(PlayerNode* player);                 // Povećava trenutni broj golova
    int getGoalLimit();
    int getLeftPlayerGoals();
    int getRightPlayerGoals();
    PlayerNode* playerNode1;
    PlayerNode* playerNode2;
};

#endif // GOALLIMIT_H
