#include "ball.h"
#include <iostream>


Ball::Ball()
{

}

Ball::Ball(std::pair<float, float> m_position, float m_radius, float m_speed)
: m_position(std::move(m_position)), m_radius(m_radius),m_speed(m_speed){}

void Ball::move(float x, float y){
    m_position.first += x;
    m_position.first += y;
}

Ball::~Ball(){}


std::pair<float, float> Ball::position() const
{
    return m_position;
}
