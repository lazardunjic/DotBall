#include "goalLimit.h"

GoalLimit::GoalLimit(int g,QObject* parent)
    : Mode(), m_goalLimit(g), m_leftPlayerGoals(0),m_rightPlayerGoals(0),playerNode1(nullptr), playerNode2(nullptr)
{}


bool GoalLimit::isGameOver() const {

    return m_leftPlayerGoals >= m_goalLimit || m_rightPlayerGoals >= m_goalLimit;
}

QString GoalLimit::getModeInfo() const
{
    return QString("Goals Mode");
}

void GoalLimit::setParameters(int param)
{
    m_goalLimit = param;
    m_leftPlayerGoals = 0;
    m_rightPlayerGoals = 0;
}

void GoalLimit::incrementGoals(PlayerNode* player)
{
    if (player == playerNode1) {
        m_leftPlayerGoals++;
    }
    else if (player == playerNode2) {
        m_rightPlayerGoals++;
    }
}

int GoalLimit::getGoalLimit()
{
    return m_goalLimit;
}
int GoalLimit::getLeftPlayerGoals() {
    return m_leftPlayerGoals;
}

int GoalLimit::getRightPlayerGoals() {
    return m_rightPlayerGoals;
}
