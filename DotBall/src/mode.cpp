#include "mode.h"
#include <thread>

Mode::Mode(){}
Mode::~Mode(){}

TimerMode::TimerMode(){}
TimerMode::TimerMode(int minutes)
{
    m_secondsLeft = 60*minutes;
}
TimerMode::~TimerMode(){}

bool TimerMode::isGameOver()
{
    if(m_secondsLeft == 0){
        return true;
    }else{
        return false;
    }
}

void TimerMode::startTimer()
{
    m_timerOn = true;
    countdown();
}

void TimerMode::countdown()
{
    while(m_secondsLeft > 0 && m_timerOn){
        std::this_thread::sleep_for(std::chrono::seconds(1));
        --m_secondsLeft;
    }
}

void TimerMode::stopTimer()
{
    m_timerOn = false;
}

std::string TimerMode::timeLeft()
{
    return std::to_string(m_secondsLeft/60) + ":" + std::to_string(m_secondsLeft%60);
}

GoalMode::GoalMode(){}
GoalMode::GoalMode(int goalLimit):m_goalLimit(goalLimit){}
GoalMode::~GoalMode(){}
bool GoalMode::isGameOver(std::pair<int,int> result){
    if(result.first == m_goalLimit || result.second == m_goalLimit){
        return true;
    }else{
        return false;
    }
}
