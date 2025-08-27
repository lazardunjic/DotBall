#include "newGameSettings.h"

#include "timermode.h"
#include "goallimit.h"

NewGameSettings::~NewGameSettings()
{

}

void NewGameSettings::setUsername(const QString &newUsername)
{
    m_username = newUsername;
}

void NewGameSettings::setNumOfPlayers(int newNumOfPlayers)
{
    m_numOfPlayers = newNumOfPlayers;
}

void NewGameSettings::setGeneratedKey(const QString &newGeneratedCode)
{
    m_generatedCode = newGeneratedCode;
}

void NewGameSettings::setTimerMode(int timeLimit)
{
    m_timeLimit = timeLimit;
    m_mode = std::make_unique<TimerMode>(timeLimit);
}

void NewGameSettings::setGoalLimitMode(int maxGoals)
{
    m_maxGoals = maxGoals;
    m_mode = std::make_unique<GoalLimitMode>(maxGoals);
}

QString NewGameSettings::username() const
{
    return m_username;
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

NewGameSettings &NewGameSettings::operator=(const NewGameSettings &other)
{
    if (this == &other) {
        return *this; // Provera samododeljivanja
    }

    m_username = other.m_username;
    m_maxGoals = other.m_maxGoals;
    m_timeLimit = other.m_timeLimit;
    m_numOfPlayers = other.m_numOfPlayers;
    m_generatedCode = other.m_generatedCode;

    m_mode.reset();

    return *this;
}

NewGameSettings::NewGameSettings() {}

NewGameSettings::NewGameSettings(const QString &username, int numOfPlayers, const QString &generatedCode, int maxGoals, int timeLimit) :
    m_maxGoals(maxGoals),
    m_timeLimit(timeLimit),
    m_numOfPlayers(numOfPlayers),
    m_generatedCode(generatedCode)
{

}



