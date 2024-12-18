#ifndef LOBBYWINDOW_H
#define LOBBYWINDOW_H

#include <QWidget>
#include <QListWidget>

class LobbyWindow : public QWidget
{
    Q_OBJECT

public:
    explicit LobbyWindow(QWidget *parent = nullptr);

    // Javne metode za manipulaciju lobby-jem
    void addPlayerToRedTeam(const QString& playerName);
    void addPlayerToBlueTeam(const QString& playerName);
    void clearLobby();
    bool containsString(QListWidget* listWidget, const QString& searchString);

private:
    // UI elementi specifični za lobby
    QListWidget* m_redTeamList;
    QListWidget* m_blueTeamList;

};

#endif // LOBBYWINDOW_H
