#ifndef BALLNODE_H
#define BALLNODE_H

#include <QGraphicsItem>

class BallNode : public QObject, public QGraphicsEllipseItem
{
    Q_OBJECT
public:
    BallNode(QGraphicsItem *parent, int scene_width);
};

#endif // BALLNODE_H
