#include "bestPlayers.h"
#include "ui_bestPlayers.h"

BestPlayers::BestPlayers(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::BestPlayers)
{
    ui->setupUi(this);
    setWindowTitle("Best Players");
}

BestPlayers::~BestPlayers()
{
    delete ui;
}

void BestPlayers::showList(){

}
