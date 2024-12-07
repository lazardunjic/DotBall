#ifndef GOALLIMIT_H
#define GOALLIMIT_H

#include "mode.h"
#include <iostream>

class GoalLimit : public Mode
{

private:
    int m_maxGoals;
    int m_currentGoals;

public:
    GoalLimit(int max);
    bool isGameOver() const override;
    QString getModeInfo() const override;
    void scoreGoal();
};

#endif // GOALLIMIT_H
