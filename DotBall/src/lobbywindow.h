#ifndef LOBBYWINDOW_H
#define LOBBYWINDOW_H

#include <QWidget>
#include <QListWidget>
#include "player.h"

class LobbyWindow : public QWidget
{
    Q_OBJECT

public:
    LobbyWindow(QWidget *parent = nullptr);

    bool addPlayerToRedTeam(const QString& playerName);
    bool addPlayerToBlueTeam(const QString& playerName);
    void clearLobby();
    bool containsString(QListWidget* listWidget, const QString& searchString);
    void setMaxPlayersPerTeam(int maxPlayers);
    void updateLobbyFromServer(const QList<Player> &redTeam, const QList<Player> &blueTeam);
    const QList<Player>& getRedTeam() const;
    const QList<Player>& getBlueTeam() const;
    bool removePlayer(const QString &username);

signals:
    void gameReady();
    void lobbyChanged();


private:
    QList<Player> m_redTeamList; // Lista za crveni tim
    QList<Player> m_blueTeamList; // Lista za plavi tim
    int m_maxPlayersPerTeam=1; //default neka bude 1

};

#endif // LOBBYWINDOW_H
