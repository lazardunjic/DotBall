#ifndef BALL_HPP
#define BALL_HPP

#include <iostream>

class Ball{

private:
    std::pair<float, float> m_position;
    float m_radius;
    float m_speed;


public:
    void move(float x, float y);

    std::pair<float, float> position() const;
};



#endif
