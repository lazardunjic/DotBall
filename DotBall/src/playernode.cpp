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
    m_timer->setInterval(12);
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
    m_moved = true;
    if (!collidesWithItem(m_allowedArea, Qt::ContainsItemShape)) {
        setPos(m_oldPos);
        m_moved = false;
        return;
    }

    for (QGraphicsItem* item : scene()->collidingItems(this)) {
        if (item == m_dissalowedCircle or item == m_dissalowedLine){
            setPos(m_oldPos);
            m_moved = false;
            return;

        }

        if (item != this and (typeid(*item)==typeid(PlayerNode))) {

            setPos(m_oldPos);
            m_moved = false;
            return;
        }
    }
}

void PlayerNode::moveUp()
{
    setOldPos();
    setPos(x(),y()-2);
    checkCollisions();
}

void PlayerNode::moveDown()
{
    setOldPos();
    setPos(x(),y()+2);
    checkCollisions();
}

void PlayerNode::moveLeft()
{
    setOldPos();
    setPos(x()-2,y());
    checkCollisions();
}

void PlayerNode::moveRight()
{
    setOldPos();
    setPos(x()+2,y());
    checkCollisions();
}



void PlayerNode::timerOutEvent()
{


    if(m_pressedKeys.contains(Qt::Key_Up) and m_pressedKeys.contains(Qt::Key_Left))
    {
        setOldPos();
        setPos(x()-sqrt(2),y()-sqrt(2));
        checkCollisions();
        if(!m_moved){
            moveUp();
        }
        if(!m_moved){
            moveLeft();
        }
    }
    else if(m_pressedKeys.contains(Qt::Key_Up) and m_pressedKeys.contains(Qt::Key_Right)){
        setOldPos();
        setPos(x()+sqrt(2),y()-sqrt(2));
        checkCollisions();
        if(!m_moved){
            moveUp();
        }
        if(!m_moved){
            moveRight();
        }
    }
    else if(m_pressedKeys.contains(Qt::Key_Down) and m_pressedKeys.contains(Qt::Key_Right)){
        setOldPos();
        setPos(x()+sqrt(2),y()+sqrt(2));
        checkCollisions();
        if(!m_moved){
            moveDown();
        }
        if(!m_moved){
            moveRight();
        }
    }
    else if(m_pressedKeys.contains(Qt::Key_Down) and m_pressedKeys.contains(Qt::Key_Left))
    {
        setOldPos();
        setPos(x()-sqrt(2),y()+sqrt(2));
        checkCollisions();
        if(!m_moved){
            moveDown();
        }
        if(!m_moved){
            moveLeft();
        }
    }
    else if(m_pressedKeys.contains(Qt::Key_Up)){
        moveUp();
    }
    else if(m_pressedKeys.contains(Qt::Key_Down))
    {
        moveDown();
    }
    else if(m_pressedKeys.contains(Qt::Key_Left))
    {
        moveLeft();
    }
    else if(m_pressedKeys.contains(Qt::Key_Right))
    {
        moveRight();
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





