#include "lobbywindow.h"
#include <QVBoxLayout>
#include <QListWidget>
#include <QPushButton>

LobbyWindow::LobbyWindow(QWidget *parent)
    : QWidget(parent)
{
}

void LobbyWindow::setMaxPlayersPerTeam(int maxPlayers)
{
    m_maxPlayersPerTeam = maxPlayers;
}

bool LobbyWindow::addPlayerToRedTeam(const QString& playerName)
{
    Player newPlayer(playerName);

    bool added = false;
    if (!m_redTeamList.contains(newPlayer) && !m_blueTeamList.contains(newPlayer) && m_redTeamList.size() < m_maxPlayersPerTeam) {
        m_redTeamList.append(newPlayer); // Dodaj u crveni tim
            added=true; //dodato je i vracam info u main da bi list widget dodao

            //qDebug() << newPlayer.username();
            //emit lobbyChanged();
    }

    if (m_redTeamList.size() == m_maxPlayersPerTeam && m_blueTeamList.size() == m_maxPlayersPerTeam) {
        emit gameReady();//ako su liste pune saljem signal da igra moze da pocne

    }

    return added;
}

bool LobbyWindow::addPlayerToBlueTeam(const QString& playerName)
{
    Player newPlayer(playerName);
    bool added=false;
    if (!m_redTeamList.contains(newPlayer) && !m_blueTeamList.contains(newPlayer) && m_blueTeamList.size() < m_maxPlayersPerTeam) {
        m_blueTeamList.append(newPlayer); // Dodaj u plavi tim
            added=true;

            emit lobbyChanged();
    }

    if (m_redTeamList.size() == m_maxPlayersPerTeam && m_blueTeamList.size() == m_maxPlayersPerTeam) {
        emit gameReady();
    }

    return added;
}

void LobbyWindow::clearLobby()
{
    m_redTeamList.clear();
    m_blueTeamList.clear();

    emit lobbyChanged();
}

void LobbyWindow::updateLobbyFromServer(const QList<Player> &redTeam, const QList<Player> &blueTeam) {
    m_redTeamList = redTeam;
    m_blueTeamList = blueTeam;

    emit lobbyChanged();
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

const QList<Player>& LobbyWindow::getRedTeam() const
{
    return m_redTeamList;
}

const QList<Player>& LobbyWindow::getBlueTeam() const
{
    return m_blueTeamList;
}

bool LobbyWindow::removePlayer(const QString &username) {
    return true;
}



