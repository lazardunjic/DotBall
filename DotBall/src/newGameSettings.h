#ifndef NEWGAMESETTINGS_H
#define NEWGAMESETTINGS_H

#include "mode.h"
#include <QString>
#include <QColor>

class NewGameSettings
{

private:
    QString m_username;
    QColor m_teamColor;
    QString m_mode;
    int m_numOfPlayers;
    QString m_generatedCode;



public:
    NewGameSettings();
    NewGameSettings(const QString &username, const QColor &teamColor, const QString &mode, int numOfPlayers, const QString &generatedKey);
    void setUsername(const QString &newUsername);
    void setTeamColor(const QColor &newTeamColor);
    void setMode(const QString &newMode);
    void setNumOfPlayers(int newNumOfPlayers);
    void setGeneratedKey(const QString &newGeneratedKey);
    QString username() const;
    QColor teamColor() const;
    QString mode() const;
    int numOfPlayers() const;
    QString generatedCode() const;
};

#endif // NEWGAMESETTINGS_H
