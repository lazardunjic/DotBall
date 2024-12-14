#ifndef BALLNODE_H
#define BALLNODE_H

#include <QGraphicsItem>
#include <QTimer>
#include <QVector2D>

class BallNode : public QObject, public QGraphicsEllipseItem
{
    Q_OBJECT
public:
    BallNode(QGraphicsItem *parent, int scene_width);
    QVector2D speed() const;
    void move();
    void setSpeed(const QVector2D &newSpeed);
    QVector2D center();

private slots:
    void slowDown();

private:
    QVector2D m_speed = {0,0};
    QTimer* m_timer;
};

#endif // BALLNODE_H
