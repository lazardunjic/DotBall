#include "ballnode.h"
#include "playernode.h"
#include <QGraphicsScene>
#include <QBrush>
#include <QPen>


BallNode::BallNode(QGraphicsItem *parent, int scene_width):QObject()
{
    setRect(0,0,scene_width/27,scene_width/27);

    QBrush brush(Qt::white);
    setBrush(brush);

    QPen pen(Qt::black);
    pen.setWidth(2);
    setPen(pen);

    m_timer = new QTimer();
    m_timer->setInterval(8);
    m_timer->start();


    connect(m_timer, &QTimer::timeout, this, &BallNode::slowDown);
    connect(m_timer, &QTimer::timeout, this, &BallNode::move);


}

BallNode::~BallNode()
{
    delete m_timer;
}


QVector2D BallNode::center()
{
    return QVector2D(pos().x() + rect().width()/2, pos().y() + rect().height()/2);
}

void BallNode::move()
{
    setOldPos(pos());
    setPos(pos().x() + m_speed.x(), pos().y() + m_speed.y());
    checkCollisions();
}

void BallNode::checkCollisions(){


    for (QGraphicsItem* item : scene()->collidingItems(this))
    {

        if (typeid(*item)==typeid(PlayerNode))
        {
            PlayerNode* player = (PlayerNode*) item;

            if(! player->moving()){

                QVector2D BallPlayerVector = center() - player->center();


                float currentSpeedDistance = speedDistancePerFrame(m_speed);
                setScaledSpeed(speed() + BallPlayerVector * QVector2D{1,1}*10, currentSpeedDistance);
                setPos(m_oldPos);

            }

        }
    }
}

void BallNode::setSpeed(const QVector2D &newSpeed)
{
    m_speed = newSpeed;
}

void BallNode::slowDown()
{
    m_speed *= 0.99;
}

float BallNode::getMoveFactor() const
{
    return moveFactor;
}

void BallNode::setOldPos(QPointF newOldPos)
{
    m_oldPos = newOldPos;
}


void BallNode::setScaledSpeed(QVector2D newSpeed, float factor)
{
    // da se ne bi akumulirala brzina lopte uvek je skaliramo da bude najvise duzine factor

    float dist = speedDistancePerFrame(newSpeed);
    float scale = dist/factor;
    setSpeed(newSpeed/scale);
}

float BallNode::speedDistancePerFrame(QVector2D speed)
{
    return sqrt(pow(speed.x(),2) + pow(speed.y(),2));
}




QVector2D BallNode::speed() const
{
    return m_speed;
}
