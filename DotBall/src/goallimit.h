#ifndef GOALLIMITMODE_H
#define GOALLIMITMODE_H

#include "mode.h"

class GoalLimitMode : public Mode {
public:
    explicit GoalLimitMode(int limit);

    bool isGameOver(const Game& game) const override;
    const char* name() const override { return "Goal Limit Mode"; }

private:
    int m_goalLimit;
};

#endif // GOALLIMITMODE_H
