#include "playernode.h"
#include <QBrush>
#include <QPen>
#include <QColor>
#include <QTimer>
#include <QGraphicsScene>
#include <QDebug>

PlayerNode::PlayerNode(QGraphicsItem *parent, Player* player, QColor color, int scene_width):QObject(),QGraphicsEllipseItem(parent),m_player(player)
{
    setRect(0,0,scene_width/25,scene_width/25);
    QBrush brush(color);
    setBrush(brush);
    QPen pen(Qt::black);
    pen.setWidth(1);
    setPen(pen);

    timer = new QTimer();
    timer->setInterval(6);
    timer->start();

    connect(timer, &QTimer::timeout, this, &PlayerNode::timerOutEvent);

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

void PlayerNode::checkPlayerCollision(){
    for (QGraphicsItem* item : scene()->collidingItems(this)) {

        if (item != this and (typeid(*item)==typeid(PlayerNode))) {

            setPos(oldPos);
            break;
        }
    }
}

void PlayerNode::timerOutEvent()
{


    if(pressedKeys.contains(Qt::Key_Up))
    {
        setOldPos();
        setPos(x(),y()-1);
        checkPlayerCollision();
    }
    if(pressedKeys.contains(Qt::Key_Down))
    {
        setOldPos();
        setPos(x(),y()+1);
        checkPlayerCollision();
    }
    if(pressedKeys.contains(Qt::Key_Left))
    {
        setOldPos();
        setPos(x()-1,y());
        checkPlayerCollision();
    }
    if(pressedKeys.contains(Qt::Key_Right))
    {
        setOldPos();
        setPos(x()+1,y());
        checkPlayerCollision();
    }



}
