#include "newGameSettings.h"

void NewGameSettings::setUsername(const QString &newUsername)
{
    m_username = newUsername;
}

void NewGameSettings::setTeamColor(const QColor &newTeamColor)
{
    m_teamColor = newTeamColor;
}


void NewGameSettings::setNumOfPlayers(int newNumOfPlayers)
{
    m_numOfPlayers = newNumOfPlayers;
}

void NewGameSettings::setGeneratedKey(const QString &newGeneratedCode)
{
    m_generatedCode = newGeneratedCode;
}

QString NewGameSettings::username() const
{
    return m_username;
}

QColor NewGameSettings::teamColor() const
{
    return m_teamColor;
}

int NewGameSettings::numOfPlayers() const
{
    return m_numOfPlayers;
}

QString NewGameSettings::generatedCode() const
{
    return m_generatedCode;
}

int NewGameSettings::maxGoals() const
{
    return m_maxGoals;
}

int NewGameSettings::timeLimit() const
{
    return m_timeLimit;
}

NewGameSettings::NewGameSettings() {}

NewGameSettings::NewGameSettings(const QString &username, const QColor &teamColor, int numOfPlayers, const QString &generatedCode, int maxGoals, int timeLimit) :
    m_teamColor(teamColor),
    m_maxGoals(maxGoals),
    m_timeLimit(timeLimit),
    m_numOfPlayers(numOfPlayers),
    m_generatedCode(generatedCode)
{
    m_mode = std::make_unique<Timer>(timeLimit);
}



void NewGameSettings::setTimerMode(int timeLimit)
{
    m_timeLimit = timeLimit;
    m_mode = std::make_unique<Timer>(timeLimit);
}

void NewGameSettings::setGoalLimitMode(int maxGoals)
{
    m_maxGoals = maxGoals;
    m_mode = std::make_unique<GoalLimit>(maxGoals);
}

