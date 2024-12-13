#include "ballnode.h"
#include <QBrush>
#include <QPen>


BallNode::BallNode(QGraphicsItem *parent, int scene_width):QObject()
{
    setRect(0,0,scene_width/27,scene_width/27);
    QBrush brush(Qt::white);
    setBrush(brush);
    QPen pen(Qt::black);
    pen.setWidth(2);
    setPen(pen);

    m_timer1 = new QTimer();
    m_timer1->setInterval(12);
    m_timer1->start();
    m_timer2 = new QTimer();
    m_timer2->setInterval(100);
    m_timer2->start();

    connect(m_timer1, &QTimer::timeout, this, &BallNode::move);
    connect(m_timer2, &QTimer::timeout, this, &BallNode::slowDown);

}

void BallNode::collideWithPlayer(QPointF playerCenter)
{
    QLineF line = QLineF(playerCenter, center());
    setRotation(line.angle());
    m_speed = 3;
}

QPointF BallNode::center()
{
    return QPointF(pos().x() + rect().width()/2, pos().y() + rect().height()/2);
}

void BallNode::move()
{

    // to fix
    double angle = rotation();

    double dy = m_speed * qSin(qDegreesToRadians(angle));
    double dx = m_speed * qCos(qDegreesToRadians(angle));
    setPos(pos().x() + dx, pos().y() + dy);
}

void BallNode::slowDown()
{
    if(m_speed > 0){
        --m_speed;
    }
}
