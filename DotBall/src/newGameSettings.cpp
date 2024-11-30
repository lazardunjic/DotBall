#include "newGameSettings.h"

void NewGameSettings::setUsername(const QString &newUsername)
{
    m_username = newUsername;
}

void NewGameSettings::setTeamColor(const QColor &newTeamColor)
{
    m_teamColor = newTeamColor;
}

void NewGameSettings::setMode(const QString &newMode)
{
    m_mode = newMode;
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

QString NewGameSettings::mode() const
{
    return m_mode;
}

int NewGameSettings::numOfPlayers() const
{
    return m_numOfPlayers;
}

QString NewGameSettings::generatedCode() const
{
    return m_generatedCode;
}

NewGameSettings::NewGameSettings() {}

NewGameSettings::NewGameSettings(const QString &username, const QColor &teamColor, const QString &mode, int numOfPlayers, const QString &generatedCode) : m_username(username),
    m_teamColor(teamColor),
    m_mode(mode),
    m_numOfPlayers(numOfPlayers),
    m_generatedCode(generatedCode)
{}
