#include "goalLimit.h"

GoalLimit::GoalLimit(int g,QObject* parent)
    : Mode(parent), m_goalLimit(g), m_currentGoals(0)
{}


bool GoalLimit::isGameOver() const
{
    return m_currentGoals >= m_goalLimit;
}

QString GoalLimit::getModeInfo() const
{
    return QString("Goals Mode");
}

void GoalLimit::setParameters(int param)
{
    m_goalLimit = param;
    m_currentGoals = 0;
}

void GoalLimit::incrementGoals()
{
    if (m_currentGoals < m_goalLimit) {
        ++m_currentGoals;
    }
}

int GoalLimit::getGoalLimit()
{
    return m_goalLimit;
}
