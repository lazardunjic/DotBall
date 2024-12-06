#ifndef BALL_HPP
#define BALL_HPP

#include <iostream>

class Ball{

private:
    std::pair<float, float> m_position;
    float m_radius;
    float m_speed;


public:
    Ball();
    Ball(std::pair<float, float> m_position, float m_radius, float m_speed);
    void move(float x, float y);

    ~Ball();

    std::pair<float, float> position() const;


    void setPosition(const std::pair<float, float> &newPosition);
    void setRadius(float newRadius);
    void setSpeed(float newSpeed);
};



#endif
