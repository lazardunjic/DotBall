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

    m_timer = new QTimer();
    m_timer->setInterval(15);
    m_timer->start();


    connect(m_timer, &QTimer::timeout, this, &BallNode::slowDown);

}


QVector2D BallNode::center()
{
    return QVector2D(pos().x() + rect().width()/2, pos().y() + rect().height()/2);
}

void BallNode::move()
{

    setPos(pos().x() + m_speed.x(), pos().y() + m_speed.y());

}

void BallNode::setSpeed(const QVector2D &newSpeed)
{
    m_speed = newSpeed;
}

void BallNode::slowDown()
{
    m_speed *= 0.98;
}

QVector2D BallNode::speed() const
{
    return m_speed;
}
