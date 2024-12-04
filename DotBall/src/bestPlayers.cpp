#include "bestPlayers.h"
#include "ui_bestPlayers.h"
#include "QPainter"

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

void BestPlayers::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    QPixmap background(":/images/lobby1.png");
    painter.drawPixmap(this->rect(), background.scaled(this->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
}
