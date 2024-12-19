#ifndef HOST_H
#define HOST_H
#include "player.h"
#include "newGameSettings.h"

class Host: public Player
{
public:
    NewGameSettings m_newGameSett;

private:
    Host(QString username, float radius, float shotRadius);
    Host();

    void setNewGameSett(const NewGameSettings& sett);
};

#endif // HOST_H
