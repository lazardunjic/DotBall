#include "movingcontrol.h"
#include <QBrush>
#include <QPen>

MovingControl::MovingControl(QGraphicsItem *parent, QSet<int>* p1, QSet<int>*p2):p1(p1),p2(p2) {
    setRect(0,0, 1000, 2000);
    QBrush brush(Qt::NoBrush);
    setBrush(brush);
    QPen pen(Qt::NoPen);
    setPen(pen);
}

MovingControl::~MovingControl()
{

}

void MovingControl::keyPressEvent(QKeyEvent *event)
{
    if(event->type()==QEvent::KeyPress)
    {
        if(((QKeyEvent*)event)->key() == Qt::Key_Up){
            p1->insert(((QKeyEvent*)event)->key());
        }
        if(((QKeyEvent*)event)->key() == Qt::Key_Down){
            p1->insert(((QKeyEvent*)event)->key());
        }
        if(((QKeyEvent*)event)->key() == Qt::Key_Left){
            p1->insert(((QKeyEvent*)event)->key());
        }
        if(((QKeyEvent*)event)->key() == Qt::Key_Right){
            p1->insert(((QKeyEvent*)event)->key());
        }
        if(((QKeyEvent*)event)->key() == Qt::Key_0){
            p1->insert(Qt::Key_Space);
        }

        if(((QKeyEvent*)event)->key() == Qt::Key_W){
            p2->insert(Qt::Key_Up);
        }
        if(((QKeyEvent*)event)->key() == Qt::Key_A){
            p2->insert(Qt::Key_Left);
        }
        if(((QKeyEvent*)event)->key() == Qt::Key_S){
            p2->insert(Qt::Key_Down);
        }
        if(((QKeyEvent*)event)->key() == Qt::Key_D){
            p2->insert(Qt::Key_Right);
        }
        if(((QKeyEvent*)event)->key() == Qt::Key_Space){
            p2->insert(Qt::Key_Space);
        }
    }
}

void MovingControl::keyReleaseEvent(QKeyEvent *event)
{
    if(event->type()==QEvent::KeyRelease)
    {
        if(((QKeyEvent*)event)->key() == Qt::Key_Up){
            p1->remove(((QKeyEvent*)event)->key());
        }
        if(((QKeyEvent*)event)->key() == Qt::Key_Down){
            p1->remove(((QKeyEvent*)event)->key());
        }
        if(((QKeyEvent*)event)->key() == Qt::Key_Left){
            p1->remove(((QKeyEvent*)event)->key());
        }
        if(((QKeyEvent*)event)->key() == Qt::Key_Right){
            p1->remove(((QKeyEvent*)event)->key());
        }
        if(((QKeyEvent*)event)->key() == Qt::Key_0){
            p1->remove(Qt::Key_Space);
        }

        if(((QKeyEvent*)event)->key() == Qt::Key_W){
            p2->remove(Qt::Key_Up);
        }
        if(((QKeyEvent*)event)->key() == Qt::Key_A){
            p2->remove(Qt::Key_Left);
        }
        if(((QKeyEvent*)event)->key() == Qt::Key_S){
            p2->remove(Qt::Key_Down);
        }
        if(((QKeyEvent*)event)->key() == Qt::Key_D){
            p2->remove(Qt::Key_Right);
        }
        if(((QKeyEvent*)event)->key() == Qt::Key_Space){
            p2->remove(Qt::Key_Space);
        }
    }

}
