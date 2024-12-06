#ifndef NEWGAMESETTINGS_H
#define NEWGAMESETTINGS_H

#include "mode.h"
#include <QString>
#include <QColor>
#include "timer.h"
#include "goalLimit.h"
#include <memory.h>

class NewGameSettings
{

private:
    QString m_username;
    QColor m_teamColor;
    std::unique_ptr<Mode> m_mode;
    int m_maxGoals;
    int m_timeLimit;
    int m_numOfPlayers;
    QString m_generatedCode;



public:
    NewGameSettings();
    NewGameSettings(const QString &username, const QColor &teamColor, int numOfPlayers, const QString &generatedCode, int maxGoals = 3, int timeLimit = 3);

    void setTimerMode(int timeLimit);
    void setGoalLimitMode(int maxGoals);
    void setUsername(const QString &newUsername);
    void setTeamColor(const QColor &newTeamColor);
    void setNumOfPlayers(int newNumOfPlayers);
    void setGeneratedKey(const QString &newGeneratedKey);

    QString username() const;
    QColor teamColor() const;
    int numOfPlayers() const;
    QString generatedCode() const;
    int maxGoals() const;
    int timeLimit() const;
};

#endif // NEWGAMESETTINGS_H
