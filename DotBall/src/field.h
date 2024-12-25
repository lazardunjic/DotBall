#ifndef FIELD_H
#define FIELD_H

#include <QGraphicsScene>
#include <QLabel>
#include "playernode.h"
#include "ballnode.h"
#include "timer.h"
#include "mode.h"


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

    float playerWidth() const;

    float playerHeight() const;

    QList<QPointF> firstTeamStartingPos() const;

    QList<QPointF> secondTeamStartingPos() const;

    void setScoreText(const QString& newScore);
    void setTimerLabelVisibility(const Mode* mode);


    QGraphicsTextItem *getTimerLabel() const;

private:
    void generateField();
    void generatePolygon(int penWidth);
    void initializeTimer(int time);
    void updateTimerLabel(const QString& time);
    void endGame();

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
    float m_playerWidth = 100;
    float m_playerHeight = 100;
    QList<QPointF> m_firstTeamStartingPos = {{0,0},{0,0}};
    QList<QPointF> m_secondTeamStartingPos = {{0,0},{0,0}};

    QGraphicsTextItem *m_teamLeftLabel;
    QGraphicsTextItem *m_teamRightLabel;
    QGraphicsTextItem* m_scoreLabel;
    QGraphicsTextItem* m_timerLabel;

    Timer* m_timer;



};

#endif // FIELD_H
