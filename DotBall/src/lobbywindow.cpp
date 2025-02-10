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
    if(m_redTeamList.size() == 1)
        return false;

    if (!m_redTeamList.contains(playerName) && !m_blueTeamList.contains(playerName) && m_redTeamList.size() < m_maxPlayersPerTeam) {
        m_redTeamList.append(playerName);
        emit playerSelectedTeam(playerName, "red");
        return true;
    }

    return false;
}

bool LobbyWindow::addPlayerToBlueTeam(const QString& playerName)
{
    if(m_blueTeamList.size() == 1)
        return false;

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
    m_redTeamList.clear();
    m_blueTeamList.clear();

    for (const QString& player : redTeam) {
        m_redTeamList.append(player);
    }

    for (const QString& player : blueTeam) {
        m_blueTeamList.append(player);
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
    QString team;

    if(m_redTeamList.removeOne(username)) {
        team = "red";
    }else if(m_blueTeamList.removeOne(username)) {
        team = "blue";
    }else {
        return false;
    }

    emit playerLeftTeam(username, team);
    return true;
}

