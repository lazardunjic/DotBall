#include "timer.h"

int Timer::getTime() const
{
    return m_time;
}

Timer::Timer(int t, QObject* parent)
    : Mode(), m_time(t > 0 ? t : 0), m_timer(new QTimer(this)) {
    // Povezujemo signal tajmera sa metodom za odbrojavanje
    connect(m_timer, &QTimer::timeout, this, &Timer::tick);
}

Timer::~Timer() {
    delete m_timer;
}

bool Timer::isGameOver() const {
    return m_time <= 0;
}

QString Timer::getModeInfo() const {
    return QString("Timer Mode");
}

void Timer::start() {
    if (m_time > 0) {
        m_timer->start(1000);
    }
}

void Timer::setParameters(int param)
{
    m_time=param;
}

void Timer::tick() {
    if (m_time > 0) {
        --m_time; // Smanjujemo preostalo vreme
        emit timeUpdated(getFormattedTime()); // Emitujemo signal sa ažuriranim vremenom

        if (m_time == 0) {
            m_timer->stop(); // Zaustavljamo tajmer
            emit timeOver(); // Emitujemo signal da je igra završena
        }
    }
}

QString Timer::getFormattedTime() const {
    int minutes = m_time / 60;
    int seconds = m_time % 60;
    return QString("%1:%2")
        .arg(minutes, 2, 10, QChar('0'))
        .arg(seconds, 2, 10, QChar('0'));
}
