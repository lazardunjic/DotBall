#include "goalLimit.h"

GoalLimit::GoalLimit(int max) :
    m_maxGoals(max), m_currentGoals(0){}

bool GoalLimit::isGameOver() const
{
    return m_currentGoals >= m_maxGoals;
}

QString GoalLimit::getModeInfo() const
{
    return QString("GoalLimit");
}

void GoalLimit::scoreGoal()
{
    if(!isGameOver()){
        ++m_currentGoals;
    }
}


