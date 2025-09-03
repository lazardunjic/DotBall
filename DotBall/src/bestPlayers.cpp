#include "bestPlayers.h"
#include "ui_bestPlayers.h"
#include <algorithm>

BestPlayers::BestPlayers(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::BestPlayers)
{
    ui->setupUi(this);
    addWin("tamara");
    //addWin("ana");
    //addWin("tamara");
}

BestPlayers::~BestPlayers()
{
    delete ui;
}

void BestPlayers::addWin(const QString &username)
{
    bool found = false;
    for (auto &player : m_players) {
        if (player.first == username) {
            player.second += 1;
            found = true;
            break;
        }
    }

    if (!found) {
        m_players.append(qMakePair(username, 1));
    }

    // Sortiraj opadajuće po broju pobeda
    std::sort(m_players.begin(), m_players.end(),
              [](const QPair<QString,int> &a, const QPair<QString,int> &b) {
                  return a.second > b.second;
              });

    updateTable();
}

QList<QPair<QString,int>> BestPlayers::getTopPlayers(int limit) const
{
    if (limit > 0 && limit < m_players.size())
        return m_players.mid(0, limit);
    return m_players;
}

void BestPlayers::updateTable()
{
    // Ako koristiš neku tabelu u UI (QTableWidget) ovde je update
    if (!ui->tableWidget_tabela)
        return;

    ui->tableWidget_tabela->clear();
    ui->tableWidget_tabela->setRowCount(m_players.size());
    ui->tableWidget_tabela->setColumnCount(2);
    ui->tableWidget_tabela->setHorizontalHeaderLabels(QStringList() << "Igrač" << "Pobede");

    for (int i = 0; i < m_players.size(); ++i) {
        ui->tableWidget_tabela->setItem(i, 0, new QTableWidgetItem(m_players[i].first));
        ui->tableWidget_tabela->setItem(i, 1, new QTableWidgetItem(QString::number(m_players[i].second)));
    }
}
void BestPlayers::setLeaderboard(const QList<QPair<QString,int>> &leaderboard)
{
    m_players = leaderboard;
    updateTable();
}


