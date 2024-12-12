#include "ballnode.h"
#include <QBrush>
#include <QPen>


BallNode::BallNode(QGraphicsItem *parent, int scene_width):QObject()
{
    setRect(0,0,scene_width/27,scene_width/27);
    QBrush brush(Qt::white);
    setBrush(brush);
    QPen pen(Qt::black);
    pen.setWidth(1);
    setPen(pen);
}
