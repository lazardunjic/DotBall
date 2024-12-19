#ifndef LOBBYWINDOW_H
#define LOBBYWINDOW_H

#include <QWidget>
#include <QListWidget>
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

    const QList<QString>& getRedTeam() const;
    const QList<QString>& getBlueTeam() const;

signals:
    void gameReady();

private:
    QList<QString> m_redTeamList; // Lista za crveni tim
    QList<QString> m_blueTeamList; // Lista za plavi tim
    int m_maxPlayersPerTeam=1; //default neka bude 1

};

#endif // LOBBYWINDOW_H
