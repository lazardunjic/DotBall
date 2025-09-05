#ifndef BESTPLAYERS_H
#define BESTPLAYERS_H

#include <QDialog>
#include <QList>
#include <QPair>
#include <QString>

namespace Ui {
class BestPlayers;
}

class BestPlayers : public QDialog
{
    Q_OBJECT

public:
    explicit BestPlayers(QWidget *parent = nullptr);
    ~BestPlayers();

    void addWin(const QString &username);
    QList<QPair<QString,int>> getTopPlayers(int limit = 10) const;
    void updateTable();


private:
    Ui::BestPlayers *ui;
    QList<QPair<QString,int>> m_players;  // (username, wins)


public slots:
     void setLeaderboard(const QList<QPair<QString,int>> &leaderboard);
};

#endif // BESTPLAYERS_H
