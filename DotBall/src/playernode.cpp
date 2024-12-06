#include "playernode.h"
#include <QBrush>
#include <QPen>
#include <QColor>
#include <QTimer>
#include <QGraphicsScene>
#include <QDebug>
#include <QGraphicsRectItem>

PlayerNode::PlayerNode(QGraphicsItem *parent, Player* player, QColor color, int scene_width):QObject(),QGraphicsEllipseItem(parent),m_player(player)
{

    setRect(0,0,scene_width/25,scene_width/25);
    QBrush brush(color);
    setBrush(brush);
    QPen pen(Qt::black);
    pen.setWidth(1);
    setPen(pen);


    m_timer = new QTimer();
    m_timer->setInterval(6);
    m_timer->start();

    connect(m_timer, &QTimer::timeout, this, &PlayerNode::timerOutEvent);

}



void PlayerNode::setOldPos()
{

    m_oldPos = pos();
}


PlayerNode::~PlayerNode(){
    delete m_player;
    delete m_timer;
}

void PlayerNode::keyPressEvent(QKeyEvent *event)
{
    if(event->type()==QEvent::KeyPress) {
        m_pressedKeys += ((QKeyEvent*)event)->key();
    }
}

void PlayerNode::keyReleaseEvent(QKeyEvent *event)
{
    if(event->type()==QEvent::KeyRelease) {
        m_pressedKeys.remove(((QKeyEvent*)event)->key());
    }
}

void PlayerNode::checkCollisions(){

    if (!collidesWithItem(m_allowedArea, Qt::ContainsItemShape)) {
        setPos(m_oldPos);
        return;
    }

    for (QGraphicsItem* item : scene()->collidingItems(this)) {
        if (item == m_dissalowedCircle or item == m_dissalowedLine){
            setPos(m_oldPos);
            break;

        }

        if (item != this and (typeid(*item)==typeid(PlayerNode))) {

            setPos(m_oldPos);
            break;
        }
    }
}


void PlayerNode::timerOutEvent()
{


    if(m_pressedKeys.contains(Qt::Key_Up))
    {
        setOldPos();
        setPos(x(),y()-1);
        checkCollisions();
    }
    if(m_pressedKeys.contains(Qt::Key_Down))
    {
        setOldPos();
        setPos(x(),y()+1);
        checkCollisions();
    }
    if(m_pressedKeys.contains(Qt::Key_Left))
    {
        setOldPos();
        setPos(x()-1,y());
        checkCollisions();
    }
    if(m_pressedKeys.contains(Qt::Key_Right))
    {
        setOldPos();
        setPos(x()+1,y());
        checkCollisions();
    }
}

void PlayerNode::setDissalowedLine(QGraphicsLineItem *newDissalowedLine)
{
    m_dissalowedLine = newDissalowedLine;
}

void PlayerNode::setDissalowedCircle(QGraphicsEllipseItem *newDissalowedCircle)
{
    m_dissalowedCircle = newDissalowedCircle;
}

void PlayerNode::setAllowedArea(QGraphicsPolygonItem *newAllowedArea)
{
    m_allowedArea = newAllowedArea;
}





