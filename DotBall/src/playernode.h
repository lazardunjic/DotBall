#ifndef PLAYERNODE_H
#define PLAYERNODE_H

#include <QGraphicsItem>
#include <QKeyEvent>
#include <QPen>
#include "player.h"
#include "ballnode.h"

class PlayerNode : public QObject, public QGraphicsEllipseItem
{
    Q_OBJECT
public:
    PlayerNode(QGraphicsItem * parent = nullptr, Player* player = nullptr, QColor color = QColor(0,0,0), QGraphicsScene* field=nullptr, BallNode* ball = nullptr);
    ~PlayerNode();

    void setAllowedArea(QGraphicsPolygonItem *newAllowedArea);
    void setDissalowedCircle(QGraphicsEllipseItem *newDissalowedCircle);
    void setDissalowedLine(QGraphicsLineItem *newDissalowedLine);
    void setShotCircle(QGraphicsScene* field);
    void setBall(BallNode *newBall);
    QVector2D center();
    QGraphicsEllipseItem *shotCircle() const;
    bool moved() const;
    bool moving() const;
    bool isShooting() const;
    float shotFactor() const;


private:
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
    void setOldPos();
    void handleCollisions();
    void moveUp();
    void moveDown();
    void moveLeft();
    void moveRight();
    void moveShotCircle();
    void moveDiagonally(float x, float y);



private slots:
    void timerOutEvent();


private:
    QGraphicsEllipseItem* m_shotCircle;
    QGraphicsPolygonItem* m_allowedArea;
    QGraphicsEllipseItem* m_dissalowedCircle;
    QGraphicsLineItem* m_dissalowedLine;
    QSet<int> m_pressedKeys;
    QTimer* m_timer;
    Player* m_player;
    BallNode* m_ball;
    QPointF m_oldPos;
    QPen* m_shotCirclePen;
    float m_ShotFactor = 6.0;
    bool m_shotPossible = true;
    bool m_moved = false;
    bool m_moving = false;
    bool m_isShooting = false;
};

#endif // PLAYERNODE_H
