#ifndef MOVINGCONTROL_H
#define MOVINGCONTROL_H
#include <QGraphicsEllipseItem>
#include <QKeyEvent>


class MovingControl:public QObject,public QGraphicsRectItem
{
    Q_OBJECT
public:
    MovingControl(QGraphicsItem* parent = nullptr, QSet<int>* playerKeys=nullptr);
    ~MovingControl();
protected:
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
private:
    QSet<int>* m_playerKeys;
};

#endif // MOVINGCONTROL_H
