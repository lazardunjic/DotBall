#include "ball.hpp"
#include <iostream>


void Ball::move(float x, float y){
    m_position.first += x;
    m_position.first += y;
}

std::pair<float, float> Ball::position() const
{
    return m_position;
}
