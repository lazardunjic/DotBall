#include "movingcontrol.h"
#include <QBrush>
#include <QPen>

MovingControl::MovingControl(QGraphicsItem *parent, QSet<int>* playerKeys):m_playerKeys(playerKeys) {
    setRect(0,0, 1000, 2000);
    QBrush brush(Qt::NoBrush);
    setBrush(brush);
    QPen pen(Qt::NoPen);
    setPen(pen);
}

MovingControl::~MovingControl()
{

}

void MovingControl::keyPressEvent(QKeyEvent *event)
{
    if(event->type()==QEvent::KeyPress)
    {
        m_playerKeys->insert(((QKeyEvent*)event)->key());
    }
}

void MovingControl::keyReleaseEvent(QKeyEvent *event)
{
    if(event->type()==QEvent::KeyRelease)
    {
        m_playerKeys->remove(((QKeyEvent*)event)->key());
    }
}

