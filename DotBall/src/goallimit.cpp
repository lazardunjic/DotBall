#include "goallimit.h"

#include "game.h"
#include "playernode.h"

GoalLimitMode::GoalLimitMode(int limit)
    : m_goalLimit(limit) {}

bool GoalLimitMode::isGameOver(const Game& game) const {
    if (game.getBluePlayerNode() && game.getBluePlayerNode()->goalNum() >= m_goalLimit)
        return true;

    if (game.getRedPlayerNode() && game.getRedPlayerNode()->goalNum() >= m_goalLimit)
        return true;

    return false;
}
