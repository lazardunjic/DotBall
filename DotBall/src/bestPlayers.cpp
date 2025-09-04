#include "bestPlayers.h"
#include "ui_bestPlayers.h"
#include <algorithm>

BestPlayers::BestPlayers(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::BestPlayers)
{
    ui->setupUi(this);
    ui->tableWidget_tabela->setColumnCount(2);
    ui->tableWidget_tabela->setHorizontalHeaderLabels(QStringList() << "Igrač" << "Pobede");
    //addWin("tamara");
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
    if (!ui || !ui->tableWidget_tabela) {
        qDebug() << "tableWidget_tabela je nullptr!";
        return;
    }
    qDebug() << "tableWidget_tabela je nullptr123!";

    ui->tableWidget_tabela->clearContents();

    int rowCount = m_players.size();
    ui->tableWidget_tabela->setRowCount(rowCount); // može biti 0, safe

    for (int i = 0; i < rowCount; ++i) {
        const auto &entry = m_players[i];
        ui->tableWidget_tabela->setItem(i, 0, new QTableWidgetItem(entry.first));
        ui->tableWidget_tabela->setItem(i, 1, new QTableWidgetItem(QString::number(entry.second)));
    }
}
void BestPlayers::setLeaderboard(const QList<QPair<QString,int>> &leaderboard)
{
    qDebug() << "setLeaderboard pozvan";
    qDebug() << "Broj igrača:" << leaderboard.size();

    m_players = leaderboard;
    qDebug() << "Leaderboard dodeljen";

    updateTable();
    qDebug() << "Tabela ažurirana";
}


