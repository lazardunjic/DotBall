#ifndef BESTPLAYERS_H
#define BESTPLAYERS_H

#include <QDialog>

namespace Ui {
class BestPlayers;
}

class BestPlayers : public QDialog
{
    Q_OBJECT

public:
     BestPlayers(QWidget *parent = nullptr);
    ~BestPlayers();
     void showList();;

private:
    Ui::BestPlayers *ui;
};
#endif // BESTPLAYERS_H
