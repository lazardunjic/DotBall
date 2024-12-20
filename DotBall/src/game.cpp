#include "game.h"


Game::Game(Ball& ball, std::pair<Team, Team>& teams) :
    m_ball(ball), m_teams(teams)
{

}


void Game::playGame()
{
    while(!gameEnded()){

        if(isGoal() == -1){
            m_teams.first.increaseScore();
            if(gameEnded()){
                break;
            }
        }
        else if(isGoal() == 1){
            m_teams.second.increaseScore();
            if(gameEnded()){
                break;
            }
        }
    }

}

bool Game::gameEnded()
{
    Mode* mode = m_settings.getMode();

    if(mode){
        return mode->isGameOver();
    }

    return false;
};

void Game::setBallHolder(const Team &newBallHolder)
{
    ballHolder = newBallHolder;
}

std::pair<int, int> Game::getCurrentResult()
{
    return std::make_pair(m_teams.first.getGoalNum(), m_teams.second.getGoalNum());
}

int Game::isGoal()//vraca -1 ako je gol postigao 1 tim, 1 ako je gol postigao tim 2 a 0 inace
{

}
