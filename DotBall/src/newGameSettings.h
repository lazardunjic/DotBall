#ifndef NEWGAMESETTINGS_H
#define NEWGAMESETTINGS_H

#include <QString>
#include <QColor>
#include <memory.h>

#include "mode.h"

class NewGameSettings
{

private:
    QString m_username;
    int m_maxGoals;
    int m_timeLimit;
    int m_numOfPlayers;
    QString m_generatedCode;

    std::unique_ptr<Mode> m_mode;


public:
    NewGameSettings();
    ~NewGameSettings();
    NewGameSettings(const QString &username, int numOfPlayers, const QString &generatedCode, int maxGoals = 3, int timeLimit = 3);

    void setUsername(const QString &newUsername);
    void setNumOfPlayers(int newNumOfPlayers);
    void setGeneratedKey(const QString &newGeneratedKey);
    void setTimerMode(int timeLimit);
    void setGoalLimitMode(int maxGoals);

    QString username() const;
    int numOfPlayers() const;
    QString generatedCode() const;
    int maxGoals() const;
    int timeLimit() const;

    Mode* getMode() const { return m_mode.get(); }

    NewGameSettings& operator=(const NewGameSettings &other);
};

#endif // NEWGAMESETTINGS_H
