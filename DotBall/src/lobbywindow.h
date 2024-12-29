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
    ~LobbyWindow();

    bool addPlayerToRedTeam(const QString& playerName);
    bool addPlayerToBlueTeam(const QString& playerName);
    void clearLobby();
    bool containsString(QListWidget* listWidget, const QString& searchString);
    void setMaxPlayersPerTeam(int maxPlayers);
    void updateLobbyFromServer(const QList<QString> &redTeam, const QList<QString> &blueTeam);
    const QList<QString>& getRedTeam() const;
    const QList<QString>& getBlueTeam() const;
    bool removePlayer(const QString &username);

signals:
    void gameReady();
    void lobbyChanged();
    void playerSelectedTeam(const QString &username, const QString &team);
    void playerLeftTeam(const QString &username, const QString &team);


private:
    QList<QString> m_redTeamList; // Lista za crveni tim
    QList<QString> m_blueTeamList; // Lista za plavi tim
    int m_maxPlayersPerTeam=1; //default neka bude 1

};

#endif // LOBBYWINDOW_H
