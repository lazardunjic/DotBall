#include "field.h"
#include <QPixmap>
#include <QBrush>

Field::Field(QObject* parent) : QGraphicsScene(parent)
{
    setSceneRect(0,0,1260,730);

    QBrush brush(Qt::white);
    QPen pen(Qt::white);
    pen.setWidth(7);

    m_fieldBounds = new QGraphicsRectItem(0,0,10*width()/12,8*height()/10);
    m_fieldBounds->setPen(pen);
    m_fieldBounds->setPos(width()/12, height()/10);


    m_middleLine = new QGraphicsLineItem(0,0,0,8*height()/10);
    m_middleLine->setPen(pen);
    m_middleLine->setPos(width()/2,height()/10);


    m_middleDot = new QGraphicsEllipseItem(0,0,width()/80, width()/80);
    m_middleDot->setBrush(brush);
    m_middleDot->setPen(pen);
    m_middleDot->setPos(width()/2 - m_middleDot->rect().width()/2, height()/2 - m_middleDot->rect().height()/2);


    m_middleCircle = new QGraphicsEllipseItem(0,0,width()/7, width()/7);
    m_middleCircle->setPen(pen);
    m_middleCircle->setPos(width()/2 - m_middleCircle->rect().width()/2, height()/2 - m_middleCircle->rect().height()/2);

    pen.setColor(QColor(192,192,192));
    m_goalLeft = new QGraphicsRectItem(0,0,width()/18, 2*height()/7);
    m_goalLeft->setPen(pen);
    m_goalLeft->setPos(width()/36, height()/2 - m_goalLeft->rect().height()/2);

    m_goalRight = new QGraphicsRectItem(0,0,width()/18, 2*height()/7);
    m_goalRight->setPen(pen);
    m_goalRight->setPos(11*width()/12, height()/2 - m_goalLeft->rect().height()/2);


    addItem(m_goalLeft);
    addItem(m_goalRight);
    addItem(m_fieldBounds);
    addItem(m_middleLine);
    addItem(m_middleDot);
    addItem(m_middleCircle);

    QPixmap pixmap(":/images/pitch.png");
    setBackgroundBrush(QBrush(pixmap));
}
Field::~Field()
{
    for(auto p : m_players){
        delete p;
    }
    delete m_ball;
    delete m_fieldBounds;
    delete m_middleCircle;
    delete m_middleDot;
    delete m_middleLine;
    delete m_goalLeft;
    delete m_goalRight;
}

void Field::addPlayer(PlayerNode *player)
{
    m_players.push_back(player);

    this->addItem(player);
}

void Field::setBall(BallNode *ball){
    m_ball = ball;

    this->addItem(ball);
}

QVector<PlayerNode *> Field::players() const
{
    return m_players;
}
