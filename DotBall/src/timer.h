#ifndef TIMER_H
#define TIMER_H

#include "mode.h"
#include <iostream>

class Timer : public Mode
{

private:
    int m_time;

public:
    Timer(int t);
    bool isGameOver() const override;
    void start();
    void tick();
};

#endif // TIMER_H
