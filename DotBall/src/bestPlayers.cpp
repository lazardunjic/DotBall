#include "bestPlayers.h"
#include "ui_bestPlayers.h"
#include <algorithm>

BestPlayers::BestPlayers(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::BestPlayers)
{
    ui->setupUi(this);
    ui->tableWidget_tabela->setColumnCount(2);

    ui->tableWidget_tabela->setHorizontalHeaderLabels(QStringList()<< "Username" << "Wins");


}

BestPlayers::~BestPlayers()
{
    delete ui;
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
        return;
    }

    ui->tableWidget_tabela->clearContents();

    int rowCount = m_players.size();
    ui->tableWidget_tabela->setRowCount(rowCount);

    for (int i = 0; i < rowCount; ++i) {
        const auto &entry = m_players[i];
        ui->tableWidget_tabela->setItem(i, 0, new QTableWidgetItem(entry.first));
        ui->tableWidget_tabela->setItem(i, 1, new QTableWidgetItem(QString::number(entry.second)));
    }
}
void BestPlayers::setLeaderboard(const QList<QPair<QString,int>> &leaderboard)
{

    m_players = leaderboard;
    updateTable();

}


