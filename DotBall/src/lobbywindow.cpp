#include "lobbywindow.h"
#include <QVBoxLayout>
#include <QListWidget>
#include <QPushButton>

LobbyWindow::LobbyWindow(QWidget *parent)
    : QWidget(parent)
{
}

bool LobbyWindow::addPlayerToRedTeam(const QString& playerName)
{
    if (!m_redTeamList.contains(playerName) && !m_blueTeamList.contains(playerName)) {
        m_redTeamList.append(playerName); // Dodaj u crveni tim
            return true;

    }
    return false;

}

bool LobbyWindow::addPlayerToBlueTeam(const QString& playerName)
{
    if (!m_redTeamList.contains(playerName) && !m_blueTeamList.contains(playerName)) {
        m_blueTeamList.append(playerName); // Dodaj u plavi tim
        return true;

    }
    return false;
}

void LobbyWindow::clearLobby()
{
    m_redTeamList.clear();
    m_blueTeamList.clear();


}

bool LobbyWindow::containsString(QListWidget* listWidget, const QString& searchString)
{
    for (int i = 0; i < listWidget->count(); ++i) {
        if (listWidget->item(i)->text() == searchString) {
            return true;
        }
    }
    return false;
}

const QList<QString>& LobbyWindow::getRedTeam() const
{
    return m_redTeamList;
}

const QList<QString>& LobbyWindow::getBlueTeam() const
{
    return m_blueTeamList;
}



