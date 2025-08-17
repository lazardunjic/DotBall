#ifndef BESTPLAYERS_H
#define BESTPLAYERS_H

#include <QDialog>
#include <QTableWidget>
#include <QPushButton>
#include <QMultiMap>
#include "player.h"


namespace Ui {
class BestPlayers;
}

class BestPlayers : public QDialog
{
    Q_OBJECT

public:
    BestPlayers(QWidget *parent = nullptr);
    ~BestPlayers();
    void addPlayer(const Player &player);


protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void onBackButtonClicked();

private:
    Ui::BestPlayers *ui;

    QMultiMap<int, QString> m_players;
    void updateTable();
    void populateWithTestData();
    void saveToFile(const QString &filePath);
    void loadFromFile(const QString &filePath);
};
#endif // BESTPLAYERS_H
