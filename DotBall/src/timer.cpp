#include "timer.h"

Timer::Timer(int t)
   : m_time(t){}

bool Timer::isGameOver() const
{
    return m_time <= 0;
}

QString Timer::getModeInfo() const
{
    return QString("Timer");
}

void Timer::start()
{
    //TO DO format ispisa vremena na ekranu.
}

void Timer::tick()
{
    if (m_time > 0){
        --m_time;
    }
}


