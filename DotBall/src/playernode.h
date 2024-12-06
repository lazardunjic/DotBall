#ifndef PLAYERNODE_H
#define PLAYERNODE_H

#include <QGraphicsItem>
#include <QKeyEvent>
#include "player.h"

class PlayerNode : public QObject, public QGraphicsEllipseItem
{
    Q_OBJECT
public:
    PlayerNode(QGraphicsItem * parent = nullptr, Player* player = nullptr, QColor color = QColor(0,0,0), int scene_width=1250);
    ~PlayerNode();

    void setAllowedArea(QGraphicsPolygonItem *newAllowedArea);

    void setDissalowedCircle(QGraphicsEllipseItem *newDissalowedCircle);

    void setDissalowedLine(QGraphicsLineItem *newDissalowedLine);

private:
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
    void setOldPos();
    void checkCollisions();
    void moveUp();
    void moveDown();
    void moveLeft();
    void moveRight();

private slots:
    void timerOutEvent();


private:
    QGraphicsPolygonItem* m_allowedArea;
    QGraphicsEllipseItem* m_dissalowedCircle;
    QGraphicsLineItem* m_dissalowedLine;
    QSet<int> m_pressedKeys;
    QTimer* m_timer;
    Player* m_player;
    QPointF m_oldPos;
    bool m_moved;
};

#endif // PLAYERNODE_H
