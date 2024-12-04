#include "playernode.h"
#include <QBrush>
#include <QPen>
#include <QColor>
#include <QTimer>
#include <QGraphicsScene>
#include <QDebug>

PlayerNode::PlayerNode(QGraphicsItem *parent, Player* player, QColor color):QObject(),QGraphicsEllipseItem(parent),m_player(player)
{
    setRect(0,0,50,50);
    QBrush brush(color);
    setBrush(brush);
    QPen pen(Qt::black);
    pen.setWidth(1);
    setPen(pen);

    timer = new QTimer();
    timer->setInterval(20);
    timer->start();

    connect(timer, &QTimer::timeout, this, &PlayerNode::timerOutEvent);

}

void PlayerNode::advance(int phase){
    if (phase == 0)
        return;

    qDebug() << "Ovde bi trebalo";
    QList<QGraphicsItem*> collidingItems = scene()->collidingItems(this);
    for (QGraphicsItem* item : collidingItems) {
        if (item != this ) {

            setPos(oldPos);
            break;
        }
    }
}

void PlayerNode::setOldPos()
{

    oldPos = pos();
}


PlayerNode::~PlayerNode(){
    delete m_player;
}

void PlayerNode::keyPressEvent(QKeyEvent *event)
{
    if(event->type()==QEvent::KeyPress) {
        pressedKeys += ((QKeyEvent*)event)->key();
    }
}

void PlayerNode::keyReleaseEvent(QKeyEvent *event)
{
    if(event->type()==QEvent::KeyRelease) {
        pressedKeys.remove(((QKeyEvent*)event)->key());
    }
}


void PlayerNode::timerOutEvent()
{
    setOldPos();


    if(pressedKeys.contains(Qt::Key_Up))
    {
        setPos(x(),y()-3);
    }
    if(pressedKeys.contains(Qt::Key_Down))
    {
        setPos(x(),y()+3);
    }
    if(pressedKeys.contains(Qt::Key_Left))
    {
        setPos(x()-3,y());
    }
    if(pressedKeys.contains(Qt::Key_Right))
    {
        setPos(x()+3,y());
    }
    QList<QGraphicsItem*> collidingItems = scene()->collidingItems(this);
    for (QGraphicsItem* item : collidingItems) {

        if (item != this ) {

            setPos(oldPos);
            break;
        }
    }

}
