#ifndef TIMER_H
#define TIMER_H

#include <QObject>
#include <QString>
#include <QTimer>
#include "mode.h"

class Timer : public Mode {
    Q_OBJECT

private:
    int m_time;      // Preostalo vreme u sekundama
    QTimer* m_timer; // Interni tajmer za odbrojavanje

public:
    explicit Timer(int t, QObject* parent = nullptr);
    ~Timer();

    bool isGameOver() const override;
    QString getModeInfo() const override;
    void setParameters(int param)override;

    void start();
    QString getFormattedTime() const;


    int getTime() const;

private slots:
    void tick();

signals:
    void timeUpdated(QString time);
    void timeOver();
};

#endif // TIMER_H
