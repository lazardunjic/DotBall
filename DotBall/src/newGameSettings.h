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
    std::unique_ptr<Mode> m_mode;
    int m_maxGoals;
    int m_timeLimit;
    int m_numOfPlayers;
    QString m_generatedCode;



public:
    NewGameSettings();
    ~NewGameSettings();
    NewGameSettings(const QString &username, int numOfPlayers, const QString &generatedCode, int maxGoals = 3, int timeLimit = 3);

    void setTimerMode(int timeLimit);
    void setGoalLimitMode(int maxGoals);
    void setUsername(const QString &newUsername);
    void setNumOfPlayers(int newNumOfPlayers);
    void setGeneratedKey(const QString &newGeneratedKey);

    QString username() const;
    int numOfPlayers() const;
    QString generatedCode() const;
    int maxGoals() const;
    int timeLimit() const;

    NewGameSettings& operator=(const NewGameSettings &other);
    Mode* getMode() const;
};

#endif // NEWGAMESETTINGS_H
