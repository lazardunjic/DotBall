#include "host.h"
#include "player.h"
Host::Host() {}

void Host::setGameSett(){
    //TODO
}

Host::Host(QString username, float radius, float shotRadius)
    : Player(username, radius, shotRadius)
{}
