#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "game.h"
#include "bestPlayers.h"
#include <QMainWindow>
#include <QWidget>
#include <QListWidget>
#include "client.h"
#include "newGameSettings.h"
#include "server.h"
#include <QMediaPlayer>
#include "newGameSettings.h"
#include "lobbywindow.h"
#include <QSoundEffect>


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    QString getPlayerUsername() const;
    QString getGameCode() const;
    void startGame();
    void removeListItem(QListWidget *listWidget, const QString &text);

protected:
    void paintEvent(QPaintEvent *event) override; // Deklaracija paintEvent funkcije

public slots:
    void start_server(quint16 port);

private slots:
    void openGameSettings();
    void openJoinGame();
    void openBestPlayers();
    void openHelpWindow();
    void openNewGameWindow();
    void backToMainMenu();
    void handleMusicToggle(bool musicOn);
    void adjustSoundVolume(int intensity);
    void handleGameOver(int goalsPNR, int goalsPNB);
    void updateTimerDisplay(QString time);
    void onGameReady();
    void handleRedLobbyClicked();
    void handleBlueLobbyClicked();
    void handleJoinRoomClicked();
    void handleCreateCodeClicked();
    void handleJoinBackClicked();
    void handleCreateBackClicked();
    void handleHostClicked();
    void handleLeaveLobbyClicked();
    void handleLeaveRed();
    void handleLeaveBlue();
    void onRadioButtonTimer(bool checked);
    void onRadioButtonGoals(bool checked);
    void handleWinner(QString winner);
    void clearInput();


    //dasdd
    //void onGameLaunch();

    void onLobbyChanged(const QList<QString> &redTeam, const QList<QString> &blueTeam);
    void onLobbyChangedClient(const QList<QString> &redTeam, const QList<QString> &blueTeam);
    void onPlayerSelectedTeam(const QString &username, const QString &team);
    void onPlayerLeftTeam(const QString &username, const QString &team);


    //server client deo
    void onHostLeft();
    void attemptConnection();
    bool attemptJoin(const QString &username, const QString &code);
    void joinedIn(const QString &username);
    void joinFailed(const QString &reason);
    void playerLeft(const QString &username, const QString &team);
    void syncTeamLists(const QList<QString> &redTeam, const QList<QString> &blueTeam);

private:
    Ui::MainWindow *ui;
    NewGameSettings m_settings;
    NewGameSettings m_clientSettings;
    QMediaPlayer *player;
    QAudioOutput *audioOutput;
    LobbyWindow* m_lobbyWindow;

    void setUpAudio();
    void setUpConnections();

    Server *m_server;
    Client *m_client;
    bool m_isHost;
    bool m_isClient;
    bool m_hostRed;
    Game* m_game = nullptr;
    BestPlayers* m_bestPlayers;
    Controller* m_controller;
    bool m_clientReadyFlag;
    bool gameOver = false;
};
#endif // MAINWINDOW_H
