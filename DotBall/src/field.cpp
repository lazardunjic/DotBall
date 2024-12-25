#include "field.h"
#include "mode.h"
#include "goalLimit.h"
#include "timer.h"
#include <QPixmap>
#include <QBrush>


Field::Field(QObject* parent) : QGraphicsScene(parent)
{
    setSceneRect(0,0,1260,730);

    generateField();
    addItem(m_fullField);
    addItem(m_goalLeft);
    addItem(m_goalRight);
    addItem(m_fieldBounds);
    addItem(m_middleLine);
    addItem(m_middleDot);
    addItem(m_middleCircle);

    m_playerWidth = (float)width()/20;
    m_playerHeight = (float)width()/20;

    m_firstTeamStartingPos = {QPointF(width()/5 - m_playerWidth/2, height()/2 - m_playerHeight/2),  QPointF(2*width()/5 - m_playerWidth/2, height()/2 - m_playerHeight/2)};
    m_secondTeamStartingPos = {QPointF(4*width()/5 - m_playerWidth/2, height()/2 - m_playerHeight/2),  QPointF(3*width()/5 - m_playerWidth/2, height()/2 - m_playerHeight/2)};

    addItem(m_teamLeftLabel);
    addItem(m_teamRightLabel);
    addItem(m_scoreLabel);
    addItem(m_timerLabel);

    QPixmap pixmap(":/images/pitch.png");
    setBackgroundBrush(QBrush(pixmap));
    initializeTimer(120);
}

Field::~Field()
{

}

void Field::generateField()
{
    QBrush brush(Qt::white);
    QPen pen(Qt::white);
    pen.setWidth(7);

    m_fieldBounds = new QGraphicsRectItem(0,0,10*width()/12,8*height()/10);
    m_fieldBounds->setPen(pen);
    m_fieldBounds->setPos(width()/12, height()/10);


    m_middleLine = new QGraphicsLineItem(0,0,0,8*height()/10);
    m_middleLine->setPen(pen);
    m_middleLine->setPos(width()/2,height()/10);


    m_middleDot = new QGraphicsEllipseItem(0,0,width()/80, width()/80);
    m_middleDot->setBrush(brush);
    m_middleDot->setPen(pen);
    m_middleDot->setPos(width()/2 - m_middleDot->rect().width()/2, height()/2 - m_middleDot->rect().height()/2);


    m_middleCircle = new QGraphicsEllipseItem(0,0,width()/7, width()/7);
    m_middleCircle->setPen(pen);
    m_middleCircle->setPos(width()/2 - m_middleCircle->rect().width()/2, height()/2 - m_middleCircle->rect().height()/2);

    pen.setColor(QColor(192,192,192));
    m_goalLeft = new QGraphicsRectItem(0,0,width()/18, 2*height()/7);
    m_goalLeft->setPen(pen);
    m_goalLeft->setPos(width()/36, height()/2 - m_goalLeft->rect().height()/2);

    m_goalRight = new QGraphicsRectItem(0,0,width()/18, 2*height()/7);
    m_goalRight->setPen(pen);
    m_goalRight->setPos(11*width()/12, height()/2 - m_goalLeft->rect().height()/2);

    m_teamLeftLabel = new QGraphicsTextItem("Team Blue");
    m_teamRightLabel = new QGraphicsTextItem("Team Red");
    m_scoreLabel = new QGraphicsTextItem("0 - 0");
    m_timerLabel = new QGraphicsTextItem("00:00");

    m_teamLeftLabel->setPos(width() / 4 - m_teamLeftLabel->boundingRect().width() / 2, 10);
    m_teamRightLabel->setPos(3 * width() / 4 - m_teamRightLabel->boundingRect().width() / 2, 10);
    m_scoreLabel->setPos(width() / 2 - m_scoreLabel->boundingRect().width() / 2, 10);
    m_timerLabel->setPos(width() / 2 - m_timerLabel->boundingRect().width() / 2, 40);

    m_teamLeftLabel->setHtml("<b><font color='blue' size='6'>Team Blue</font></b>");
    m_teamRightLabel->setHtml("<b><font color='red' size='6'>Team Red</font></b>");


    generatePolygon(pen.width());
}


void Field::initializeTimer(int time)
{
    m_timer = new Timer(time, this);
    m_timerLabel->setPlainText(m_timer->getFormattedTime());

    connect(m_timer, &Timer::timeUpdated, this, &Field::updateTimerLabel);
    connect(m_timer, &Timer::timeOver, this, &Field::endGame);

    m_timer->start();
}
void Field::updateTimerLabel(const QString& time)
{
    m_timerLabel->setPlainText(time);
}

void Field::endGame()
{

    QGraphicsTextItem* gameOverLabel = new QGraphicsTextItem("Game over");
    QFont font;
    font.setPointSize(30);
    gameOverLabel->setFont(font);
    gameOverLabel->setDefaultTextColor(Qt::red);
    gameOverLabel->setPos(width()/2 - gameOverLabel->boundingRect().width()/2, height()/2 - gameOverLabel->boundingRect().height()/2);

    addItem(gameOverLabel);
}



void Field::generatePolygon(int penWidth)
{
    QRectF leftGoal = m_goalLeft->sceneBoundingRect();
    QRectF field = m_fieldBounds->sceneBoundingRect();
    QRectF rightGoal = m_goalRight->sceneBoundingRect();

    QPolygonF polygon;

    polygon << QPointF(leftGoal.topLeft().x() + penWidth, leftGoal.topLeft().y() + penWidth)            //leftGoal.topLeft
            << QPointF(leftGoal.topRight().x(), leftGoal.topRight().y() + penWidth)                     //leftGoal.topRight
            << QPointF(field.topLeft().x() +  penWidth, field.topLeft().y() + penWidth)                 //field.topLeft
            << QPointF(field.topRight().x() -  penWidth, field.topRight().y() + penWidth)               //field.topRight
            << QPointF(rightGoal.topLeft().x(), rightGoal.topLeft().y() + penWidth)                     //rightGoal.topLeft
            << QPointF(rightGoal.topRight().x() -  penWidth, rightGoal.topRight().y() + penWidth)       //rightGoal.topRight
            << QPointF(rightGoal.bottomRight().x() -  penWidth, rightGoal.bottomRight().y() - penWidth) //rightGoal.bottomRight
            << QPointF(rightGoal.bottomLeft().x(), rightGoal.bottomLeft().y() - penWidth)               //rightGoal.bottomLeft
            << QPointF(field.bottomRight().x() -  penWidth, field.bottomRight().y() - penWidth)         //field.bottomRight
            << QPointF(field.bottomLeft().x() +  penWidth, field.bottomLeft().y() - penWidth)           //field.bottomLeft
            << QPointF(leftGoal.bottomRight().x(), leftGoal.bottomRight().y() - penWidth)               //leftGoal.bottomRight
            << QPointF(leftGoal.bottomLeft().x() + penWidth, leftGoal.bottomRight().y() - penWidth);    //leftGoal.bottomLeft

    m_goalPosts.append(QPointF(leftGoal.topRight().x(), leftGoal.topRight().y() + penWidth));
    m_goalPosts.append(QPointF(rightGoal.topLeft().x(), rightGoal.topLeft().y() + penWidth));
    m_goalPosts.append(QPointF(rightGoal.bottomLeft().x(), rightGoal.bottomLeft().y() - penWidth));
    m_goalPosts.append(QPointF(leftGoal.bottomRight().x(), leftGoal.bottomRight().y() - penWidth));

    m_fullField = new QGraphicsPolygonItem(polygon);
    m_fullField->setOpacity(0);
}

QGraphicsTextItem *Field::getTimerLabel() const
{
    return m_timerLabel;
}



QList<QPointF> Field::secondTeamStartingPos() const
{
    return m_secondTeamStartingPos;
}

void Field::setScoreText(const QString &newScore)
{
    if(m_scoreLabel){
        m_scoreLabel->setPlainText(newScore);
    }
}

void Field::setTimerLabelVisibility(const Mode *mode)
{
    if(m_timerLabel){
        if(dynamic_cast<const GoalLimit*>(mode)){
            m_timerLabel->setVisible(false);
        }
        else if(dynamic_cast<const Timer*>(mode)){
            m_timerLabel->setVisible(true);
        }
    }
}


QList<QPointF> Field::firstTeamStartingPos() const
{
    return m_firstTeamStartingPos;
}

float Field::playerHeight() const
{
    return m_playerHeight;
}

float Field::playerWidth() const
{
    return m_playerWidth;
}

QList<QPointF> Field::goalPosts() const
{
    return m_goalPosts;
}

void Field::addPlayer(PlayerNode *player)
{
    m_players.push_back(player);

    this->addItem(player);
}

void Field::setBall(BallNode *ball){
    m_ball = ball;

    this->addItem(ball);
}

QVector<PlayerNode *> Field::players() const
{
    return m_players;
}

QGraphicsRectItem *Field::fieldBounds() const
{
    return m_fieldBounds;
}

QGraphicsRectItem *Field::goalLeft() const
{
    return m_goalLeft;
}

QGraphicsRectItem *Field::goalRight() const
{
    return m_goalRight;
}

QGraphicsPolygonItem *Field::fullField() const
{
    return m_fullField;
}

QGraphicsLineItem *Field::middleLine() const
{
    return m_middleLine;
}

QGraphicsEllipseItem *Field::middleCircle() const
{
    return m_middleCircle;
}

QGraphicsEllipseItem *Field::middleDot() const
{
    return m_middleDot;
}


