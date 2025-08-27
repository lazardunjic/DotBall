#include "goallimit.h"

#include "game.h"
#include "playernode.h"

GoalLimitMode::GoalLimitMode(int limit)
    : m_goalLimit(limit) {}

bool GoalLimitMode::isGameOver(const Game& game) const {
    if (game.getPlayerNode1() && game.getPlayerNode1()->goalNum() >= m_goalLimit)
        return true;

    if (game.getPlayerNode2() && game.getPlayerNode2()->goalNum() >= m_goalLimit)
        return true;

    return false;
}
