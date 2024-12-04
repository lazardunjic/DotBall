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

private:
    QVector<PlayerNode*> m_players;
    BallNode* m_ball;
};

#endif // FIELD_H
