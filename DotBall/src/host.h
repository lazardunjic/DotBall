#ifndef HOST_H
#define HOST_H
#include "player.h"
#include "gameSettings.h"

class Host: public Player
{
public:
    GameSett gameSett;

private:
    Host(QString username, float radius, float shotRadius);
    Host();

    void setGameSett();;
};

#endif // HOST_H
