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
    BallNode(QGraphicsItem *parent, bool onServer, int scene_width, QGraphicsPolygonItem* allowedArea, QList<QPointF> goalPosts);
    ~BallNode();
    QVector2D speed() const;
    void setSpeed(const QVector2D &newSpeed);
    QVector2D center();
    void handleCollisions();
    void setOldPos(QPointF newOldPos);
    void setScaledSpeed(QVector2D newSpeed, float factor);
    float speedDistancePerFrame(QVector2D speed);
    float getMoveFactor() const;
    Direction closestEdgeDirection();

    void setSlowDownFactor(float newSlowDownFactor);

private:
    void calculateEdges();
    float distanceToEdge(Edge edge, int i);
    bool hitThePost();
    QVector2D closestPost();

private slots:
    void move();
    void slowDown();

private:
    bool m_onServer;
    QVector2D m_speed = {0,0};
    QTimer* m_timer = nullptr;
    QPointF m_oldPos;
    float moveFactor = 1.8;
    float m_slowDownFactor = 0.99;
    QGraphicsPolygonItem* m_allowedArea;
    QList<Edge> m_areaEdges;
    QList<QPointF> m_goalPosts;
};

#endif // BALLNODE_H
