#include "ballnode.h"
#include "playernode.h"
#include <QGraphicsScene>
#include <QBrush>
#include <QPen>


BallNode::BallNode(QGraphicsItem *parent, bool onServer, int scene_width, QGraphicsPolygonItem* allowedArea, QList<QPointF> goalPosts):QObject(),
    m_allowedArea(allowedArea), m_goalPosts(goalPosts)
{
    setRect(0,0,scene_width/27,scene_width/27);

    m_onServer = onServer;

    calculateEdges();

    QBrush brush(Qt::white);
    setBrush(brush);

    QPen pen(Qt::black);
    pen.setWidth(2);
    setPen(pen);

    if(onServer){
        m_timer = new QTimer();
        m_timer->setInterval(10);
        m_timer->start();


        connect(m_timer, &QTimer::timeout, this, &BallNode::slowDown);
        connect(m_timer, &QTimer::timeout, this, &BallNode::move);
    }


}

BallNode::~BallNode()
{
    if(m_timer)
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
    handleCollisions();
}

void BallNode::handleCollisions(){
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

    if(!collidesWithItem(m_allowedArea, Qt::ContainsItemShape)){

        if(hitThePost()){
            QVector2D closest = closestPost();
            QVector2D BallPlayerVector = center() - closest;


            float currentSpeedDistance = speedDistancePerFrame(m_speed);
            setScaledSpeed(speed() + BallPlayerVector * QVector2D{1,1}*10, currentSpeedDistance);
        }
        else{
            Direction direction = closestEdgeDirection();

            if(direction == VERTICAL){
                m_speed = {-m_speed.x(), m_speed.y()};
            }else if(direction == HORIZONTAL){
                m_speed = {m_speed.x(), -m_speed.y()};
            }
        }
        setPos(m_oldPos);
    }


}

void BallNode::setSpeed(const QVector2D &newSpeed)
{
    m_speed = newSpeed;
}

void BallNode::slowDown()
{
    m_speed *= m_slowDownFactor;
}

void BallNode::setSlowDownFactor(float newSlowDownFactor)
{
    m_slowDownFactor = newSlowDownFactor;
}

float BallNode::getMoveFactor() const
{
    return moveFactor;
}



void BallNode::calculateEdges()
{
    QPolygonF polygon = m_allowedArea->polygon();
    int n = std::size(polygon);

    for(int i = 0;i<n;i++)
    {
        int k = i, m;

        if(i == n-1){
            m = 0;
        }else{
            m = i+1;
        }

        Edge edge;
        edge.A = polygon[k];
        edge.B = polygon[m];

        if(edge.A.x() == edge.B.x())
        {
            edge.dir = VERTICAL;
        }
        else
        {
            edge.dir = HORIZONTAL;
        }
        m_areaEdges.append(edge);
    }
}

Direction BallNode::closestEdgeDirection()
{
    float minDistance = distanceToEdge(m_areaEdges[0], 0);
    Direction direction = m_areaEdges[0].dir;

    for(int i = 1; i < std::size(m_areaEdges); i++){
        float dist = distanceToEdge(m_areaEdges[i], i);
        if(dist < minDistance){
            minDistance = dist;
            direction = m_areaEdges[i].dir;
        }
    }
    return direction;
}

float BallNode::distanceToEdge(Edge edge, int i)
{

    QVector2D vectorAB = QVector2D(edge.B - edge.A);
    QVector2D vectorCenterA = center() - QVector2D(edge.A);

    float t = (QVector2D::dotProduct(vectorAB, vectorCenterA) / (pow(edge.B.x() - edge.A.x(),2) + pow(edge.B.y() - edge.A.y(),2)));

    if(t < 0)
    {

        return sqrt(pow(center().x() - edge.A.x(),2) + pow(center().y() - edge.A.y(),2));
    }
    else if(t>1)
    {

        return sqrt(pow(center().x() - edge.B.x(),2) + pow(center().y() - edge.B.y(),2));
    }
    else
    {
        float numerator = abs((edge.B.x() - edge.A.x()) * (edge.A.y() - center().y()) + (edge.A.x() - center().x()) * (edge.B.y() - edge.A.y()));
        float denominator = sqrt(pow(edge.B.x() - edge.A.x(),2) + pow(edge.B.y() - edge.A.y(),2));

        return numerator/denominator;
    }
}

bool BallNode::hitThePost()
{

    if(center().x() >= m_goalPosts[0].x() and center().x() <= m_goalPosts[1].x()
        and center().y() >= m_goalPosts[0].y() and center().y() <= m_goalPosts[2].y()){

        return true;
    }
    return false;
}

QVector2D BallNode::closestPost()
{
    QPointF closest = m_goalPosts[0];
    float minDistance = sqrt(pow(center().x() - m_goalPosts[0].x(),2) + pow(center().y() - m_goalPosts[0].y(),2));
    for(int i = 1; i < std::size(m_goalPosts); i++){
        float distance = sqrt(pow(center().x() - m_goalPosts[i].x(),2) + pow(center().y() - m_goalPosts[i].y(),2));
        if(distance < minDistance){
            minDistance = distance;
            closest = m_goalPosts[i];
        }
    }

    return QVector2D(closest);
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
