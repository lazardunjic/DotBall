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
    bool added = false;
    if (!m_redTeamList.contains(playerName) && !m_blueTeamList.contains(playerName) && m_redTeamList.size() < m_maxPlayersPerTeam) {
        m_redTeamList.append(playerName);
        added=true;

        emit playerSelectedTeam(playerName, "red");
        //emit lobbyChanged();
    }

    return added;
}

bool LobbyWindow::addPlayerToBlueTeam(const QString& playerName)
{
    bool added=false;
    if (!m_redTeamList.contains(playerName) && !m_blueTeamList.contains(playerName) && m_blueTeamList.size() < m_maxPlayersPerTeam) {
        m_blueTeamList.append(playerName);
        added=true;

        emit playerSelectedTeam(playerName, "blue");
        //emit lobbyChanged();
    }

    return added;
}

void LobbyWindow::clearLobby()
{
    m_redTeamList.clear();
    m_blueTeamList.clear();
}

void LobbyWindow::updateLobbyFromServer(const QList<QString> &redTeam, const QList<QString> &blueTeam) {
    clearLobby();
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
    if(m_redTeamList.contains(username) || m_blueTeamList.contains(username)){

        if(m_redTeamList.contains(username)){
            m_redTeamList.removeOne(username);
            emit playerLeftTeam(username, "red");
        }

        if(m_blueTeamList.contains(username)){
            m_blueTeamList.removeOne(username);
            emit playerLeftTeam(username, "blue");
        }

        return true;
        emit lobbyChanged();

    }else{
        return false;
    }
}
