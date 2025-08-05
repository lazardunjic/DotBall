#ifndef MOVINGCONTROL_H
#define MOVINGCONTROL_H
#include <QGraphicsEllipseItem>
#include <QKeyEvent>


class MovingControl:public QObject,public QGraphicsRectItem
{
    Q_OBJECT
public:
    MovingControl(QGraphicsItem* parent = nullptr, QSet<int>* p1=nullptr, QSet<int>* p2=nullptr);
    ~MovingControl();
protected:
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
private:
    QSet<int>* p1;
    QSet<int>* p2;
};

#endif // MOVINGCONTROL_H
