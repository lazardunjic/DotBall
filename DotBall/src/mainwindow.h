#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QListWidget>
#include "client.h"
#include "newGameSettings.h"
#include "server.h"
#include <QMediaPlayer>
#include "newGameSettings.h"
#include "timer.h"
#include "goalLimit.h"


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
    QString getHostUsername() const;
    QString getPlayerUsername() const;
    QString getGameCode() const;
    void startGame();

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
    void on_pushButton_back_cg_clicked();
    void on_pushButton_join_jr_clicked();
    void on_pushButton_back_jr_clicked();
    void on_pushButton_host_cg_clicked();
    void on_pushButton_leave_lobby_clicked();
    void on_pushButton_red_lobby_clicked();
    void on_pushButton_blue_lobby_clicked();
    void on_pushButton_createCode_cg_clicked();
    bool containsString(QListWidget* listWidget, const QString& searchString);
    void handleMusicToggle(bool musicOn);
    void adjustSoundVolume(int intensity);
    void handleGameOver();
    void updateTimerDisplay(QString time);

    //server client deo
    void attemptConnection();
    void connectedToServer();
    bool attemptJoin(const QString &username, const QString &code);
    void joinedIn(const QString &username);
    void joinFailed(const QString &reason);
    void messageReceived(const QString &sender, const QString &text);
    void sendMessage();
    void disconnectedFromServer();
    void playerLeft(const QString &username);

private:
    Ui::MainWindow *ui;
    NewGameSettings m_settings;
    QMediaPlayer *player;
    QAudioOutput *audioOutput;
    Timer *m_timer;
    Mode *m_currentMode;

    void setUpAudio();
    void setUpConnections();

    Server *m_server;
    Client *m_client;
    bool m_isHost;
    bool m_isClient;
};
#endif // MAINWINDOW_H
