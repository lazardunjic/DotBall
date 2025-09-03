#ifndef PLAYERNODE_H
#define PLAYERNODE_H

#include <QGraphicsItem>
#include <QKeyEvent>
#include <QPen>
#include <QSoundEffect>
#include "player.h"
#include "ballnode.h"

class PlayerNode : public QObject, public QGraphicsEllipseItem
{
    Q_OBJECT
public:
    PlayerNode(QGraphicsItem * parent = nullptr, bool onServer = true, Player* player = nullptr, QColor color = QColor(0,0,0), float width = 100,
               float height = 100, QGraphicsPolygonItem* allowedArea = nullptr, BallNode* ball = nullptr);
    ~PlayerNode();

    void setAllowedArea(QGraphicsPolygonItem *newAllowedArea);
    void setDissalowedCircle(QGraphicsEllipseItem *newDissalowedCircle);
    void setDissalowedLine(QGraphicsLineItem *newDissalowedLine);
    void setShotCircle(QGraphicsScene* field);
    void setBall(BallNode *newBall);
    QVector2D center();
    QGraphicsEllipseItem *shotCircle() const;
    bool moving() const;


    void setSpeed(const QVector2D &newSpeed);

    int goalNum();
    Player* player() const{ return m_player;}

    void increaseScore();

    void processGoal();

    QGraphicsLineItem *getDissalowedLine() const;

    QGraphicsEllipseItem *getDissalowedCircle() const;

    QSet<int>* pressedKeys() const;
    void moveShotCircle();





    void setPressedKeys(QSet<int> newPressedKeys);

private:
    // void keyPressEvent(QKeyEvent* event) override;
    // void keyReleaseEvent(QKeyEvent* event) override;
    void setOldPos();
    void handleCollisions();
    void addSpeed(float x, float y);
    void scaleSpeed();
    void move();
    QSoundEffect m_kickSound;




private slots:
    void timerOutEvent();

//razmisliti o dodavanju polja field u playerNode da bi mogli da implemntiramo
//f-ju setMovementLimits ovde
private:
    bool m_onServer;
    QGraphicsEllipseItem* m_shotCircle = nullptr;
    QGraphicsPolygonItem* m_allowedArea;
    QGraphicsEllipseItem* m_dissalowedCircle = nullptr;
    QGraphicsLineItem* m_dissalowedLine = nullptr;
    QSet<int>* m_pressedKeys;
    QTimer* m_timer = nullptr;
    Player* m_player;
    BallNode* m_ball;
    QVector2D m_speed = {0,0};
    QPointF m_oldPos;
    QPen* m_shotCirclePen = nullptr;
    float m_ShotFactor = 6.0;
    bool m_shotPossible = true;
    bool m_moving = false;
    bool m_hitBounds = false;
};

#endif // PLAYERNODE_H
