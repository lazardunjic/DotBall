#ifndef PLAYER_H
#define PLAYER_H

#include "ball.h"
#include <QString>

class Player
{
public:
    Player();
    Player(QString username, float radius, float shootRadius);
    ~Player();
    void movePlayer(std::pair<float,float> posChange);
    void shoot(Ball ball);
    QString username() const;
    float speed() const;
    void setSpeed(float newSpeed);

    std::pair<float, float> position() const;
    void setPosition(const std::pair<float, float> &newPosition);

private:
    QString m_username;
    std::pair<float, float> m_position;
    float m_radius;
    float m_shootRadius;
    float m_speed;


};

#endif // PLAYER_H
