#ifndef TIMER_H
#define TIMER_H

#include "mode.h"

class Timer : public Mode
{

private:
    int m_time;

public:
    Timer(int t);
    bool isGameOver() const override;
    QString getModeInfo() const override;
    void start();
    void tick();
};

#endif // TIMER_H
