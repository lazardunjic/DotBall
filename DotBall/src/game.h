#ifndef GAME_H
#define GAME_H

#include <QGraphicsView>
#include "field.h"
#include "newGameSettings.h"
#include <QTimer>
#include "playernode.h"
#include "movingcontrol.h"
#include "server.h"
#include "client.h"
#include "lobbywindow.h"

enum Goal{
    LEFT_PLAYER_SCORED,
    RIGHT_PLAYER_SCORED,
    NO_GOAL
};

class Game : public QObject
{
    Q_OBJECT
public:
    Game(NewGameSettings* settings, bool isServer, bool isHostRed, Server* server, Client* client, const QString &redPlayer, const QString &bluePlayer);
    ~Game();

    void beginGame();
    void endGame();
    void kickOff();
    void setMovementLimits(PlayerNode* player);
    void eraseMovementLimits();

    Field *field() const;


    NewGameSettings *settings() const;

    int getElapsedTime() const;

    PlayerNode *getBluePlayerNode() const;

    PlayerNode *getRedPlayerNode() const;



protected:

    //void closeEvent(QCloseEvent *event) override;
    void playGame();
    bool gameEnded();
    std::pair<int,int> getCurrentResult();
    Goal isGoal();
    void setBeginingPositions();
    void startGame();
    //void updateBestPlayers(BestPlayers bp); to implement;

    //void setTimerLabel(QString& time);

signals:
    void gameOver(int goalsPNR, int goalsPNB);
    void winnerDecided(const QString &username);



public slots:
    void unfreezeGame(float factor, bool timerFlag);
    void updatePositions(QPointF posPN1, QPointF posPN2, QPointF posBall, int blueShootCircle, int redShootCircle);
    void updateScoreTime(int goalsPN1,int goalsPN2,int timeLeft);
    void onGameOver(int goalsPNR, int goalsPNB);
    void onTimeOver();

private:
    bool m_isServer;
    MovingControl* m_control;
    Field* m_field;
    BallNode* m_ball;
    QTimer *m_timer = nullptr;
    NewGameSettings * m_settings;
    PlayerNode* m_bluePlayerNode;
    PlayerNode* m_redPlayerNode;
    PlayerNode* m_clientNode;
    bool m_gameOverHandled = false;
    Server *m_server;
    Client *m_client;
    bool m_timerFlag = false;
    bool m_gameStarted;
    QString m_bluePlayerUsername;
    QString m_redPlayerUsername;
};

#endif // GAME_H
