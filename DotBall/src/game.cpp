#include "game.h"


Game::Game(Ball& ball, std::pair<Team, Team>& teams) :
    m_ball(ball), m_teams(teams)
{

}


void Game::beginGame()
{

}

void Game::endGame()
{

};

void Game::setBallHolder(const Team &newBallHolder)
{
    ballHolder = newBallHolder;
}

void Game::kickOff()
{

}

void Game::keyCallback()
{

}

std::pair<int, int> Game::getCurrentResult()
{
    return std::make_pair(m_teams.first.goalNum(), m_teams.second.goalNum());
}

// bool Game::isGoal()
// {

// }
