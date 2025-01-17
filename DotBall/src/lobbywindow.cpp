#include "lobbywindow.h"
#include <QVBoxLayout>
#include <QListWidget>
#include <QPushButton>

LobbyWindow::LobbyWindow(QWidget *parent)
    : QWidget(parent)
{
}

LobbyWindow::~LobbyWindow()
{
}

void LobbyWindow::setMaxPlayersPerTeam(int maxPlayers)
{
    m_maxPlayersPerTeam = maxPlayers;
}

bool LobbyWindow::addPlayerToRedTeam(const QString& playerName)
{
    if (!m_redTeamList.contains(playerName) && !m_blueTeamList.contains(playerName) && m_redTeamList.size() < m_maxPlayersPerTeam) {
        m_redTeamList.append(playerName);
        emit playerSelectedTeam(playerName, "red");
        return true;
    }

    return false;
}

bool LobbyWindow::addPlayerToBlueTeam(const QString& playerName)
{
    if (!m_redTeamList.contains(playerName) && !m_blueTeamList.contains(playerName) && m_blueTeamList.size() < m_maxPlayersPerTeam) {
        m_blueTeamList.append(playerName);
        emit playerSelectedTeam(playerName, "blue");
        return true;
    }

    return false;
}

void LobbyWindow::clearLobby()
{
    m_redTeamList.clear();
    m_blueTeamList.clear();
}

void LobbyWindow::updateLobbyFromServer(const QList<QString>& redTeam, const QList<QString>& blueTeam) {
    // Dodavanje novih igrača u crveni tim
    for (const QString& player : redTeam) {
        if (!m_redTeamList.contains(player)) {
            m_redTeamList.append(player);
            emit playerSelectedTeam(player, "red");
        }
    }

    // Dodavanje novih igrača u plavi tim
    for (const QString& player : blueTeam) {
        if (!m_blueTeamList.contains(player)) {
            m_blueTeamList.append(player);
            emit playerSelectedTeam(player, "blue");
        }
    }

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

bool LobbyWindow::removePlayer(const QString &username) {
    if(m_redTeamList.contains(username) || m_blueTeamList.contains(username)){

        if(m_redTeamList.contains(username)){
            m_redTeamList.removeOne(username);
            emit playerLeftTeam(username, "red");
            updateLobbyFromServer(m_redTeamList,m_blueTeamList);
        }

        if(m_blueTeamList.contains(username)){
            m_blueTeamList.removeOne(username);
            emit playerLeftTeam(username, "blue");
            updateLobbyFromServer(m_redTeamList,m_blueTeamList);

        }

        return true;

    }else{
        return false;
    }
}
