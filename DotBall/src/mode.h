#ifndef MODE_HPP
#define MODE_HPP

#include <atomic>
#include <string>

class Mode
{
public:
    Mode();
    virtual bool isGameOver() = 0;

    virtual ~Mode();
};

class TimerMode : public Mode{
public:
    TimerMode();
    TimerMode(int seconds);
    ~TimerMode();
    bool isGameOver();
    void startTimer();
    void countdown();
    void stopTimer();
    std::string timeLeft();

private:
    std::atomic<int> m_secondsLeft;
    std::atomic<bool> m_timerOn = false;
};

class GoalMode : public Mode{
    GoalMode();
    GoalMode(int goalLimit);
    ~GoalMode();
    bool isGameOver(std::pair<int,int> result);

private:
    int m_goalLimit;
};

#endif
