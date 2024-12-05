#ifndef FIELD_H
#define FIELD_H

#include <QGraphicsScene>
#include "playernode.h"
#include "ballnode.h"


class Field : public QGraphicsScene
{
public:
    Field(QObject * parent = nullptr);
    ~Field();

    void addPlayer(PlayerNode* player);
    void setBall(BallNode* ball);

    QVector<PlayerNode *> players() const;

private:
    QVector<PlayerNode*> m_players;
    BallNode* m_ball;
    QGraphicsRectItem* m_fieldBounds;
    QGraphicsLineItem* m_middleLine;
    QGraphicsEllipseItem* m_middleDot;
    QGraphicsEllipseItem* m_middleCircle;
    QGraphicsRectItem* m_goalLeft;
    QGraphicsRectItem* m_goalRight;



};

#endif // FIELD_H
