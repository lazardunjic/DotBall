#include "lobbywindow.h"
#include <QVBoxLayout>
#include <QListWidget>
#include <QPushButton>

LobbyWindow::LobbyWindow(QWidget *parent)
    : QWidget(parent),
    m_redTeamList(new QListWidget(this)),
    m_blueTeamList(new QListWidget(this))
{
}

void LobbyWindow::addPlayerToRedTeam(const QString& playerName)
{
    if (!containsString(m_redTeamList, playerName) && !containsString(m_blueTeamList, playerName)) {
         m_redTeamList->addItem(playerName);
    }
}

void LobbyWindow::addPlayerToBlueTeam(const QString& playerName)
{
    if (!containsString(m_redTeamList, playerName) && !containsString(m_blueTeamList, playerName)) {
        m_blueTeamList->addItem(playerName);
    }
}

void LobbyWindow::clearLobby()
{
    m_redTeamList->clear();
    m_blueTeamList->clear();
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
