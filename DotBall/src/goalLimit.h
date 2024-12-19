#ifndef GOALLIMIT_H
#define GOALLIMIT_H

#include "mode.h"

class GoalLimit : public Mode
{
    Q_OBJECT

private:
    int m_goalLimit;
    int m_currentGoals;

public:
    explicit GoalLimit(int g,QObject* parent = nullptr);
    bool isGameOver() const override;
    QString getModeInfo() const override;
    void setParameters(int param) override; // Postavljanje broja golova
    void incrementGoals();                 // Povećava trenutni broj golova
    int getGoalLimit();
};

#endif // GOALLIMIT_H
