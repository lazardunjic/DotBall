#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QListWidget>
#include "client.h"
#include "newGameSettings.h"
#include "server.h"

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

protected:
    void paintEvent(QPaintEvent *event) override; // Deklaracija paintEvent funkcije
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

private:
    Ui::MainWindow *ui;
    NewGameSettings m_settings;

    Server *server;
    Client *client;
    bool isHost;
};
#endif // MAINWINDOW_H
