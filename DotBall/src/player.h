#ifndef PLAYER_H
#define PLAYER_H

#include "ball.h"
#include <QString>
#include "gameSettings.h"

class Player
{
public:
    Player();
    Player(QString username);
    Player(QString username, float radius, float shotRadius);
    ~Player();
    void movePlayer(std::pair<float,float> posChange);
    void shoot(Ball ball);
    QString username() const;
    float speed() const;
    void setSpeed(float newSpeed);
    std::pair<float, float> position() const;
    void setPosition(const std::pair<float, float> &newPosition);    
    bool operator==(const Player& other) const;
    void setGameSett(const GameSett &newGameSett);

protected: //changed to protected because of class Host
    QString m_username;
    std::pair<float, float> m_position;
    float m_radius;
    float m_shotRadius;
    float m_speed;
    GameSett m_gameSett;



};

#endif // PLAYER_H
