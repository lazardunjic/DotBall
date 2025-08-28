#include "playernode.h"
#include <QBrush>
#include <QPen>
#include <QColor>
#include <QTimer>
#include <QGraphicsScene>
#include <QDebug>
#include <QGraphicsRectItem>


PlayerNode::PlayerNode(QGraphicsItem *parent, bool onServer, Player* player, QColor color, float width, float height, QGraphicsPolygonItem* allowedArea, BallNode* ball)
    :QObject(),QGraphicsEllipseItem(parent), m_player(player), m_allowedArea(allowedArea), m_ball(ball)
{
    m_onServer = onServer;

    setRect(0,0, width, height);
    QBrush brush(color);
    setBrush(brush);
    QPen pen(Qt::black);
    pen.setWidth(1);
    setPen(pen);

    m_pressedKeys = new QSet<int>();


    m_timer = new QTimer();
    m_timer->setInterval(15);
    m_timer->start();

    connect(m_timer, &QTimer::timeout, this, &PlayerNode::timerOutEvent);

    m_kickSound.setSource(QUrl::fromLocalFile(":/sounds/ballKick.wav"));
    m_kickSound.setVolume(1);


}


PlayerNode::~PlayerNode()
{
    delete m_pressedKeys;
    delete m_player;
    delete m_timer;
    delete m_shotCirclePen;
}

void PlayerNode::setOldPos()
{

    m_oldPos = pos();
}




// void PlayerNode::keyPressEvent(QKeyEvent *event)
// {
//     if(event->type()==QEvent::KeyPress)
//     {
//         m_pressedKeys.insert(((QKeyEvent*)event)->key());
//     }
// }

// void PlayerNode::keyReleaseEvent(QKeyEvent *event)
// {
//     if(event->type()==QEvent::KeyRelease)
//     {
//         m_pressedKeys->remove(((QKeyEvent*)event)->key());
//     }
// }

void PlayerNode::handleCollisions()
{
    m_hitBounds = false;
    if (!collidesWithItem(m_allowedArea, Qt::ContainsItemShape))
    {
        setPos(m_oldPos);
        moveShotCircle();
        m_hitBounds = true;
        m_moving = false;
        return;
    }

    for (QGraphicsItem* item : scene()->collidingItems(this))
    {
        if (typeid(*item)==typeid(BallNode))
        {

            BallNode * ball = (BallNode*) item;

            QVector2D BallPlayerVector = ball->center() - center();


            ball->setScaledSpeed(ball->speed() + BallPlayerVector * QVector2D{1,1},
                                 std::max(ball->speedDistancePerFrame(ball->speed()), ball->getMoveFactor()));


            setPos(m_oldPos);
            return;
        }
        if (item == m_dissalowedCircle){

            setPos(m_oldPos);
            QVector2D fieldCenter = QVector2D(m_dissalowedCircle->pos().x() + m_dissalowedCircle->rect().width()/2,
                                         m_dissalowedCircle->pos().y() + m_dissalowedCircle->rect().height()/2);

            QVector2D thisPlayerVector = center() - fieldCenter;
            thisPlayerVector.normalize();

            addSpeed(thisPlayerVector.x()*2, thisPlayerVector.y()*2);
            return;
        }
        if(item == m_dissalowedLine)
        {
            setPos(m_oldPos);
            moveShotCircle();
            m_hitBounds = true;
            m_moving = false;

            return;

        }
        if (item != this and (typeid(*item)==typeid(PlayerNode)))
        {

            PlayerNode* player = (PlayerNode*)item;
            setPos(m_oldPos);
            QVector2D thisPlayerVector = center() - player->center();
            thisPlayerVector.normalize();

            addSpeed(thisPlayerVector.x()*2, thisPlayerVector.y()*2);
            if(!player->moving()){
                player->addSpeed(thisPlayerVector.x()*(-2), thisPlayerVector.y()*(-2));
            }


            moveShotCircle();
            m_moving = false;

            return;
        }
    }
}

void PlayerNode::setShotCircle(QGraphicsScene* field)
{
    m_shotCirclePen = new QPen(Qt::white);
    m_shotCircle = new QGraphicsEllipseItem();
    m_shotCircle->setRect(0,0,field->width()/14, field->width()/14);
    m_shotCirclePen->setWidth(2);
    m_shotCirclePen->setStyle(Qt::DotLine);
    m_shotCircle->setPen(*m_shotCirclePen);

    m_shotCircle->setPos(pos().x() + rect().width()/2 - m_shotCircle->rect().width() / 2, pos().y() + rect().height()/2 - m_shotCircle->rect().height() / 2);
    field->addItem(m_shotCircle);
}

QVector2D PlayerNode::center()
{
    return QVector2D(pos().x() + rect().width()/2, pos().y() + rect().height()/2);
}



void PlayerNode::moveShotCircle()
{
    m_shotCircle->setPos(pos().x() + rect().width()/2 - m_shotCircle->rect().width() / 2, pos().y() + rect().height()/2 - m_shotCircle->rect().height() / 2);
}

void PlayerNode::addSpeed(float x, float y)
{
    m_speed = {m_speed.x() + x, m_speed.y() + y};
    scaleSpeed();
}

void PlayerNode::scaleSpeed(){
    float dist = sqrt(pow(m_speed.x(),2) + pow(m_speed.y(),2));
    float scale = 1.0;
    if(dist > 2.0){
        scale = 2.0/dist;
    }
    m_speed *= scale;
}

void PlayerNode::move()
{

    setOldPos();

    setPos(pos().x()+m_speed.x(), pos().y()+m_speed.y());
    moveShotCircle();
    handleCollisions();

    float x = m_speed.x();
    float y = m_speed.y();

    if(m_hitBounds){
        setPos(pos().x(), pos().y() + 2*m_speed.y());
        setSpeed({x,0});
        scaleSpeed();
        moveShotCircle();
        handleCollisions();
    }
    if(m_hitBounds){
        setPos(pos().x() + 2*m_speed.x(), pos().y());
        setSpeed({0,y});
        scaleSpeed();
        moveShotCircle();
        handleCollisions();
    }


}


void PlayerNode::timerOutEvent()
{
    if(m_onServer){

        m_moving = true;
        if(m_pressedKeys->contains(Qt::Key_Up) and m_pressedKeys->contains(Qt::Key_Left))
        {
            addSpeed(-1.0, -1.0);
        }
        else if(m_pressedKeys->contains(Qt::Key_Up) and m_pressedKeys->contains(Qt::Key_Right))
        {
            addSpeed(1.0, -1.0);
        }
        else if(m_pressedKeys->contains(Qt::Key_Down) and m_pressedKeys->contains(Qt::Key_Right))
        {
            addSpeed(1.0, 1.0);
        }
        else if(m_pressedKeys->contains(Qt::Key_Down) and m_pressedKeys->contains(Qt::Key_Left))
        {
            addSpeed(-1.0, 1.0);

        }
        else if(m_pressedKeys->contains(Qt::Key_Up))
        {
            addSpeed(0, -1.0);
        }
        else if(m_pressedKeys->contains(Qt::Key_Down))
        {
            addSpeed(0, 1.0);
        }
        else if(m_pressedKeys->contains(Qt::Key_Left))
        {
            addSpeed(-1.0, 0);
        }
        else if(m_pressedKeys->contains(Qt::Key_Right))
        {
            addSpeed(1.0, 0);
        }else{
            m_moving = false;
        }


        if(m_pressedKeys->contains(Qt::Key_Space))
        {
            if(m_shotPossible)
            {

                m_shotCirclePen->setWidth(4);
                m_shotCircle->setPen(*m_shotCirclePen);

                if(m_ball->collidesWithItem(m_shotCircle))
                {
                    QVector2D BallPlayerVector = m_ball->center() - center();

                    m_ball->setScaledSpeed(m_ball->speed() + BallPlayerVector * QVector2D{1,1}, m_ShotFactor);
                    m_shotPossible = false;

                    m_pressedKeys->remove(Qt::Key_Space);

                    QTimer::singleShot(500, this, [this](){m_shotPossible = true;});
                    m_kickSound.play();

                }


            }
        }else if(!m_pressedKeys->contains(Qt::Key_Space))
        {
            m_shotCirclePen->setWidth(2);
            m_shotCircle->setPen(*m_shotCirclePen);
        }
        move();
        m_speed *= 0.96;
    } else {
        if(m_pressedKeys->contains(Qt::Key_Space))
        {

            m_shotCirclePen->setWidth(4);
            m_shotCircle->setPen(*m_shotCirclePen);



            //QTimer::singleShot(500, this, [this](){m_shotPossible = true;});
            m_kickSound.play();



        }else if(!m_pressedKeys->contains(Qt::Key_Space))
        {
            m_shotCirclePen->setWidth(2);
            m_shotCircle->setPen(*m_shotCirclePen);
        }
    }

}

void PlayerNode::setPressedKeys(QSet<int> newPressedKeys)
{
    *m_pressedKeys = newPressedKeys;
}





QSet<int>* PlayerNode::pressedKeys() const
{
    return m_pressedKeys;
}

QGraphicsEllipseItem *PlayerNode::getDissalowedCircle() const
{
    return m_dissalowedCircle;
}

QGraphicsLineItem *PlayerNode::getDissalowedLine() const
{
    return m_dissalowedLine;
}

void PlayerNode::setSpeed(const QVector2D &newSpeed)
{
    m_speed = newSpeed;
}

int PlayerNode::goalNum()
{
    return m_player->getGoalNum();
}

void PlayerNode::increaseScore()
{
    m_player->increaseScore();
}

void PlayerNode::processGoal()
{
    m_ball->setSlowDownFactor(0.99);
    this->increaseScore();
}

bool PlayerNode::moving() const
{
    return m_moving;
}



QGraphicsEllipseItem *PlayerNode::shotCircle() const
{
    return m_shotCircle;
}

void PlayerNode::setBall(BallNode *newBall)
{
    m_ball = newBall;
}

void PlayerNode::setDissalowedLine(QGraphicsLineItem *newDissalowedLine)
{
    m_dissalowedLine = newDissalowedLine;
}

void PlayerNode::setDissalowedCircle(QGraphicsEllipseItem *newDissalowedCircle)
{
    m_dissalowedCircle = newDissalowedCircle;
}

void PlayerNode::setAllowedArea(QGraphicsPolygonItem *newAllowedArea)
{
    m_allowedArea = newAllowedArea;
}





