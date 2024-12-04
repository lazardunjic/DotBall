#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "gameSettings.h"
#include "joinGame.h"
#include "bestPlayers.h"
#include <QPainter>
#include <QDialog>
#include "help.h"
#include "newGame.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->pushButton_settings,&QPushButton::clicked,this,&MainWindow::openGameSettings);
    connect(ui->pushButton_joinGame, &QPushButton::clicked, this, &MainWindow::openJoinGame);
    connect(ui->pushButton_bestPlayers, &QPushButton::clicked, this, &MainWindow::openBestPlayers);


    connect(ui->pushButton_help,&QPushButton::clicked,this,&MainWindow::openHelpWindow);
    connect(ui->pushButton_newGame,&QPushButton::clicked,this,&MainWindow :: openNewGameWindow);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::openHelpWindow(){
    Help helpWindow(this);
    helpWindow.exec();
}

void MainWindow :: openNewGameWindow(){
    NewGame newGameWindow(this);
    newGameWindow.exec();
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    QMainWindow::paintEvent(event); // Poziva originalni paintEvent

    QPainter painter(this);
    QPixmap background(":/images/background.jpeg");
    painter.drawPixmap(this->rect(), background);
}
void MainWindow::openGameSettings() {
    GameSett dialog(this);


    if (dialog.exec() == QDialog::Accepted) {
        int intensity = dialog.getSoundIntensity();
        bool music = dialog.isMusicOn();

        // Iskoristi ove vrednosti u aplikaciji
        qDebug() << "Sound Intensity:" << intensity;
        qDebug() << "Music On:" << music;
    }
}
void MainWindow::openJoinGame() {
    JoinGame dialog(this);

    if (dialog.exec() == QDialog::Accepted) {
        QString username = dialog.getUsername();
        QString gameCode = dialog.getGameCode();

        qDebug() << "Username:" << username;
        qDebug() << "Game Code:" << gameCode;

        // Dalja logika za pridruživanje igri...
    }
}
void MainWindow::openBestPlayers()
{
    BestPlayers dialog(this);
    dialog.exec();
}

