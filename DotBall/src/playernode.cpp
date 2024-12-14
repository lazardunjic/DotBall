#include "playernode.h"
#include <QBrush>
#include <QPen>
#include <QColor>
#include <QTimer>
#include <QGraphicsScene>
#include <QDebug>
#include <QGraphicsRectItem>


PlayerNode::PlayerNode(QGraphicsItem *parent, Player* player, QColor color, QGraphicsScene* field, BallNode* ball):QObject(),QGraphicsEllipseItem(parent),m_player(player), m_ball(ball)
{

    setRect(0,0,field->width()/20, field->width()/20);
    QBrush brush(color);
    setBrush(brush);
    QPen pen(Qt::black);
    pen.setWidth(1);
    setPen(pen);

    m_timer = new QTimer();
    m_timer->setInterval(15);
    m_timer->start();

    connect(m_timer, &QTimer::timeout, this, &PlayerNode::timerOutEvent);

}


PlayerNode::~PlayerNode(){
    delete m_player;
    delete m_timer;
    delete m_shotCirclePen;
}

void PlayerNode::setOldPos()
{

    m_oldPos = pos();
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
        moveShotCircle();
        m_moved = false;
        return;
    }

    for (QGraphicsItem* item : scene()->collidingItems(this)) {
        if (item == m_dissalowedCircle or item == m_dissalowedLine){
            setPos(m_oldPos);
            moveShotCircle();
            m_moved = false;
            return;

        }

        if (item != this and (typeid(*item)==typeid(PlayerNode))) {

            setPos(m_oldPos);
            moveShotCircle();
            m_moved = false;
            return;
        }
    }
}

void PlayerNode::setShotCircle(QGraphicsScene* field)
{
    m_shotCirclePen = new QPen(Qt::white);
    m_shotCircle = new QGraphicsEllipseItem();
    m_shotCircle->setRect(0,0,field->width()/14, field->width()/14);
    m_shotCirclePen->setWidth(2);
    m_shotCirclePen->setStyle(Qt::DotLine);
    m_shotCircle->setPen(*m_shotCirclePen);

    m_shotCircle->setPos(pos().x() + rect().width()/2 - m_shotCircle->rect().width() / 2, pos().y() + rect().height()/2 - m_shotCircle->rect().height() / 2);
    field->addItem(m_shotCircle);
}

QVector2D PlayerNode::center()
{
    return QVector2D(pos().x() + rect().width()/2, pos().y() + rect().height()/2);
}

void PlayerNode::moveUp()
{
    setOldPos();
    setPos(x(),y()-2);
    moveShotCircle();
    checkCollisions();
}

void PlayerNode::moveDown()
{
    setOldPos();
    setPos(x(),y()+2);
    moveShotCircle();
    checkCollisions();
}

void PlayerNode::moveLeft()
{
    setOldPos();
    setPos(x()-2,y());
    moveShotCircle();
    checkCollisions();
}

void PlayerNode::moveRight()
{
    setOldPos();
    setPos(x()+2,y());
    moveShotCircle();
    checkCollisions();
}

void PlayerNode::moveDiagonally(float vertical, float horizontal){
    setOldPos();
    setPos(x() + vertical, y() + horizontal);
    moveShotCircle();
    checkCollisions();
}

void PlayerNode::moveShotCircle()
{
    m_shotCircle->setPos(pos().x() + rect().width()/2 - m_shotCircle->rect().width() / 2, pos().y() + rect().height()/2 - m_shotCircle->rect().height() / 2);
}







void PlayerNode::timerOutEvent()
{


    if(m_pressedKeys.contains(Qt::Key_Up) and m_pressedKeys.contains(Qt::Key_Left))
    {
        moveDiagonally(-sqrt(2), -sqrt(2));

        if(!m_moved){
            moveUp();
        }
        if(!m_moved){
            moveLeft();
        }
    }
    else if(m_pressedKeys.contains(Qt::Key_Up) and m_pressedKeys.contains(Qt::Key_Right))
    {
        moveDiagonally(sqrt(2), -sqrt(2));

        if(!m_moved){
            moveUp();
        }
        if(!m_moved){
            moveRight();
        }
    }
    else if(m_pressedKeys.contains(Qt::Key_Down) and m_pressedKeys.contains(Qt::Key_Right))
    {
        moveDiagonally(sqrt(2), sqrt(2));

        if(!m_moved){
            moveDown();
        }
        if(!m_moved){
            moveRight();
        }
    }
    else if(m_pressedKeys.contains(Qt::Key_Down) and m_pressedKeys.contains(Qt::Key_Left))
    {
        moveDiagonally(-sqrt(2), sqrt(2));

        if(!m_moved){
            moveDown();
        }
        if(!m_moved){
            moveLeft();
        }
    }
    else if(m_pressedKeys.contains(Qt::Key_Up))
    {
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

    if(m_pressedKeys.contains(Qt::Key_Space)){
        if(m_shotPossible){
            m_shotCirclePen->setWidth(4);
            m_shotCircle->setPen(*m_shotCirclePen);
            if(m_ball->collidesWithItem(m_shotCircle)){
                m_ball->setSpeed(m_ball->speed()*=3);
                m_pressedKeys.remove(Qt::Key_Space);
                m_shotPossible = false;
                QTimer::singleShot(500, this, [this](){m_shotPossible = true;});
                m_shotFactor = 5.0;
            }
        }
    }else if(!m_pressedKeys.contains(Qt::Key_Space)){
        m_shotFactor = 0.0;
        m_shotCirclePen->setWidth(2);
        m_shotCircle->setPen(*m_shotCirclePen);
    }

}

QGraphicsEllipseItem *PlayerNode::shotCircle() const
{
    return m_shotCircle;
}

float PlayerNode::shotFactor() const
{
    return m_shotFactor;
}




void PlayerNode::setBall(BallNode *newBall)
{
    m_ball = newBall;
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





