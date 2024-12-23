#include "team.h"

void Team::addPlayer(Player* player){
    m_players.push_back(player);
}

void Team::increaseScore(){
    m_goalNum++;
}

void Team::chooseTeam(){}

void Team::generateNodes(Field* field, BallNode* ball)
{
    for(Player* player : m_players){
        PlayerNode* playerNode = new PlayerNode(nullptr, player, m_color, field->playerWidth(),
                                                 field->playerHeight(), field->fullField(), ball);

        m_playerNodes.append(playerNode);
        qDebug() << std::size(m_playerNodes);
    }
}

void Team::setStartingPos(QList<QPointF> positions)
{
    int n = std::size(m_playerNodes);
    for(int i = 0; i < n; i++){
        qDebug() << m_playerNodes[i]->rect();
        m_playerNodes[i]->setPos(positions[i]);
    }
}

PlayerNode *Team::player()
{
   return m_playerNodes[0];
}

void Team::generateShootCircles(Field* field)
{
    for(PlayerNode* player : m_playerNodes){
        player->setShotCircle(field);
    }
}

int Team::getGoalNum() const
{
    return m_goalNum;
}

QList<PlayerNode *> Team::playerNodes() const
{
    return m_playerNodes;
}

Team::Team()
{

}

Team::Team(const std::list<Player *> &players, QColor color) : m_players(players), m_color(color)
{}

Team::~Team()
{}

