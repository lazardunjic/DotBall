#ifndef TIMERMODE_H
#define TIMERMODE_H

#include <QObject>
#include <QString>
#include <QTimer>
#include "mode.h"

class TimerMode : public Mode {
    Q_OBJECT
private:
    int m_time;
    int m_remainingTime;        // Preostalo vreme u sekundama
    QTimer* m_timer; // Interni tajmer za odbrojavanje
public:
    explicit TimerMode(int t, QObject* parent = nullptr);
    ~TimerMode();
    bool isGameOver(const Game& game) const override;
    const char* name() const override { return "Timer Mode"; }
    void start();
    QString getFormattedTime() const;
    int getTime() const;
    int remainingTime() const;
    void pause();

private slots:
    void tick();
signals:
    void timeUpdated(QString time);
    void timeOver();
};
#endif // TIMERMODE_H
