#ifndef BALLNODE_H
#define BALLNODE_H

#include <QGraphicsItem>
#include <QTimer>
#include <QVector2D>

class BallNode : public QObject, public QGraphicsEllipseItem
{
    Q_OBJECT
public:
    BallNode(QGraphicsItem *parent, int scene_width);
    ~BallNode();
    QVector2D speed() const;
    void move();
    void setSpeed(const QVector2D &newSpeed);
    QVector2D center();
    void checkCollisions();
    void setOldPos(QPointF newOldPos);
    void setScaledSpeed(QVector2D newSpeed, float factor);
    float speedDistancePerFrame(QVector2D speed);
    float getMoveFactor() const;

private slots:
    void slowDown();

private:
    QVector2D m_speed = {0,0};
    QTimer* m_timer;
    QPointF m_oldPos;
    float moveFactor = sqrt(2);
};

#endif // BALLNODE_H
