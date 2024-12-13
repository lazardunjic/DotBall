#ifndef BALLNODE_H
#define BALLNODE_H

#include <QGraphicsItem>
#include <QTimer>

class BallNode : public QObject, public QGraphicsEllipseItem
{
    Q_OBJECT
public:
    BallNode(QGraphicsItem *parent, int scene_width);
    void collideWithPlayer(QPointF playerCenter);
    QPointF center();

private slots:
    void move();
    void slowDown();

private:
    float m_speed = 0;
    QTimer* m_timer1;
    QTimer* m_timer2;
};

#endif // BALLNODE_H
