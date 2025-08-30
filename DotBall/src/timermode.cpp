#include "timermode.h"

#include "game.h"

TimerMode::TimerMode(int t, QObject* parent)
    : Mode(parent), m_time(t > 0 ? t : 0), m_timer(new QTimer(this)) {
    connect(m_timer, &QTimer::timeout, this, &TimerMode::tick);
}

int TimerMode::remainingTime() const
{
    return m_remainingTime;
}

void TimerMode::pause()
{
    if(m_timer->isActive()){
        m_timer->stop();
    }
}

bool TimerMode::isGameOver(const Game& game) const {
    return m_remainingTime <= 0;
}

int TimerMode::getTime() const
{
    return m_time;
}

TimerMode::~TimerMode() {
    delete m_timer;
}

void TimerMode::start() {
    if (!m_timer->isActive() && m_time > 0) {
        m_timer->start(1000);
    }
}

QString TimerMode::getFormattedTime() const
{
    int minutes = m_time / 60;
    int seconds = m_time % 60;

    return QString::asprintf("%02d:%02d", minutes, seconds);

}

void TimerMode::tick() {
    if (m_time > 0) {
        --m_time; // Smanjujemo preostalo vreme
        qDebug() << m_time;
        emit timeUpdated(getFormattedTime()); // Emitujemo signal sa ažuriranim vremenom

        if (m_time == 0) {
            m_timer->stop(); // Zaustavljamo tajmer
            emit timeOver(); // Emitujemo signal da je igra završena
        }
    }
}

