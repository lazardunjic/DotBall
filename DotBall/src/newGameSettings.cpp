#include "newGameSettings.h"
#include "timer.h"
#include "goalLimit.h"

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

    if(other.m_mode->getModeInfo() == "Timer Mode"){
        Timer* timerMode = dynamic_cast<Timer*>(other.m_mode.get());

        if(timerMode){
            m_mode = std::make_unique<Timer>(timerMode->getTime());
        }
    }
    else if(other.m_mode->getModeInfo() == "Goals Mode"){
        GoalLimit* goalsMode = dynamic_cast<GoalLimit*>(other.m_mode.get());

        if(goalsMode){
            m_mode = std::make_unique<GoalLimit>(goalsMode->getGoalLimit());
        }
    }

    return *this;
}

Mode*NewGameSettings::getMode() const
{
    return m_mode.get();
}

NewGameSettings::NewGameSettings() {}

NewGameSettings::NewGameSettings(const QString &username, int numOfPlayers, const QString &generatedCode, int maxGoals, int timeLimit) :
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

