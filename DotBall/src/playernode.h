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
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
    void setOldPos();

    void checkPlayerCollision();
private slots:
    void timerOutEvent();


private:
    QSet<int> pressedKeys;
    QTimer* timer;
    Player* m_player;
    QPointF oldPos;
};

#endif // PLAYERNODE_H
