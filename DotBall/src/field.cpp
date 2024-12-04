#include "field.h"
#include <QPixmap>
#include <QBrush>

Field::Field(QObject* parent) : QGraphicsScene(parent)
{
    setSceneRect(0,0,1260,730);

    QPixmap pixmap(":/images/pitch.png");
    setBackgroundBrush(QBrush(pixmap));
}
Field::~Field(){}

void Field::addPlayer(PlayerNode *player)
{
    m_players.push_back(player);

    this->addItem(player);
}

void Field::setBall(BallNode *ball){
    m_ball = ball;

    this->addItem(ball);
}
