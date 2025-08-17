#include "player.h"
#include "client.h"
#include <cmath>

Player::Player()
{

}
Player::Player(QString username):
    m_username(username)
{

}
Player::Player(QString username, float radius, float shotRadius) :
    m_username(username), m_radius(radius), m_shotRadius(shotRadius)
{

}

Player::~Player()
{
}

void Player::movePlayer(std::pair<float, float> posChange)
{
    m_position.first += posChange.first;
    m_position.second += posChange.second;
}

QString Player::username() const
{
    return m_username;
}

float Player::speed() const
{
    return m_speed;
}

void Player::setSpeed(float newSpeed)
{
    m_speed = newSpeed;
}

std::pair<float, float> Player::position() const
{
    return m_position;
}

void Player::setPosition(const std::pair<float, float> &newPosition)
{
    m_position = newPosition;
}

void Player::setGameSett(const GameSett &newGameSett)
{
    m_gameSett = newGameSett;
}
bool Player::operator==(const Player& other) const
{
    return m_username == other.m_username;
}

int Player::getGoalNum() const
{
    return goalNum;
}

void Player::increaseScore()
{
    ++goalNum;
}






