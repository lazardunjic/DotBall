#include "host.h"
#include "player.h"
Host::Host() {}

void Host::setNewGameSett(const NewGameSettings &sett)
{
    m_newGameSett = sett;
}


Host::Host(QString username, float radius, float shotRadius)
    : Player(username, radius, shotRadius)
{}
