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
    QGraphicsRectItem *fieldBounds() const;
    QGraphicsRectItem *goalLeft() const;
    QGraphicsRectItem *goalRight() const;
    QGraphicsPolygonItem *fullField() const;
    QGraphicsLineItem *middleLine() const;
    QGraphicsEllipseItem *middleCircle() const;
    QGraphicsEllipseItem *middleDot() const;
    QList<QPointF> goalPosts() const;

private:
    void generateField();
    void generatePolygon(int penWidth);

private:
    QVector<PlayerNode*> m_players;
    BallNode* m_ball;
    QGraphicsRectItem* m_fieldBounds;
    QGraphicsLineItem* m_middleLine;
    QGraphicsEllipseItem* m_middleDot;
    QGraphicsEllipseItem* m_middleCircle;
    QGraphicsRectItem* m_goalLeft;
    QGraphicsRectItem* m_goalRight;
    QGraphicsPolygonItem* m_fullField;
    QList<QPointF> m_goalPosts;
    QGraphicsTextItem *m_teamLeftLabel;
    QGraphicsTextItem *m_teamRightLabel;
    QGraphicsTextItem* m_scoreLabel;
    QGraphicsTextItem* m_timerLabel;



};

#endif // FIELD_H
