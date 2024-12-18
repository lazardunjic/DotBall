#ifndef LOBBYWINDOW_H
#define LOBBYWINDOW_H

#include <QWidget>
#include <QListWidget>

class LobbyWindow : public QWidget
{
    Q_OBJECT

public:
    LobbyWindow(QWidget *parent = nullptr);

    // Javne metode za manipulaciju lobby-jem
    bool addPlayerToRedTeam(const QString& playerName);
    bool addPlayerToBlueTeam(const QString& playerName);
    void clearLobby();
    bool containsString(QListWidget* listWidget, const QString& searchString);

    const QList<QString>& getRedTeam() const;
    const QList<QString>& getBlueTeam() const;

private:
    QList<QString> m_redTeamList; // Lista za crveni tim
    QList<QString> m_blueTeamList; // Lista za plavi tim

};

#endif // LOBBYWINDOW_H
