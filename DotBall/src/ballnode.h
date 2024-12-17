#ifndef BALLNODE_H
#define BALLNODE_H

#include <QGraphicsItem>
#include <QTimer>
#include <QVector2D>

enum Direction{
    HORIZONTAL,
    VERTICAL
};

struct Edge{
    QPointF A;
    QPointF B;
    enum Direction dir;
};

class BallNode : public QObject, public QGraphicsEllipseItem
{
    Q_OBJECT
public:
    BallNode(QGraphicsItem *parent, int scene_width, QGraphicsPolygonItem* allowedArea);
    ~BallNode();
    QVector2D speed() const;
    void setSpeed(const QVector2D &newSpeed);
    QVector2D center();
    void checkCollisions();
    void setOldPos(QPointF newOldPos);
    void setScaledSpeed(QVector2D newSpeed, float factor);
    float speedDistancePerFrame(QVector2D speed);
    float getMoveFactor() const;
    void calculateEdges();
    Direction closestEdgeDirection();

private:
    float distanceToEdge(Edge edge, int i);

private slots:
    void move();
    void slowDown();

private:
    QVector2D m_speed = {0,0};
    QTimer* m_timer;
    QPointF m_oldPos;
    float moveFactor = 1.8;
    QGraphicsPolygonItem* m_allowedArea;
    QList<Edge> m_areaEdges;
};

#endif // BALLNODE_H
