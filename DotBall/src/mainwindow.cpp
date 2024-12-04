#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "gameSettings.h"
#include "bestPlayers.h"
#include <QPainter>
#include <QDialog>
#include "help.h"
#include "QRandomGenerator"
#include "newGame.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentWidget(ui->firstpage);

    connect(ui->pushButton_settings,&QPushButton::clicked,this,&MainWindow::openGameSettings);
    connect(ui->pushButton_bestPlayers, &QPushButton::clicked, this, &MainWindow::openBestPlayers);
    connect(ui->pushButton_help,&QPushButton::clicked,this,&MainWindow::openHelpWindow);
    connect(ui->pushButton_newGame, &QPushButton::clicked, this, &MainWindow::openNewGameWindow);
    connect(ui->pushButton_joinGame, &QPushButton::clicked, this, &MainWindow::openJoinGame);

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
    ui->stackedWidget->setCurrentWidget(ui->createpage); // Prikazuje stranicu "createpage"

}
void MainWindow::backToMainMenu()
{
    ui->stackedWidget->setCurrentWidget(ui->firstpage); // Vraća na glavnu stranicu
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    // Pozivanje originalnog paintEvent-a
    QMainWindow::paintEvent(event);

    // Inicijalizacija glavnog painter-a
    QPainter painter(this);

    // Postavljanje osnovne pozadine
    QPixmap background(":/images/background.jpeg");
    painter.drawPixmap(this->rect(), background);

    // Provera trenutne stranice u stackedWidget-u
    if (ui->stackedWidget->currentWidget() == ui->joinpage) {
        // Randomizovana pozadina za "joinpage"
        int randomNum = QRandomGenerator::global()->bounded(2) + 1;
        QPixmap backgroundJoinPage(":/images/lobby" + QString::number(randomNum) + ".png");
        painter.drawPixmap(ui->joinpage->geometry(), backgroundJoinPage);
    } else if (ui->stackedWidget->currentWidget() == ui->createpage) {
        // Randomizovana pozadina za "createpage"
        int randomNum = QRandomGenerator::global()->bounded(2) + 1;
        QPixmap backgroundCreatePage(":/images/lobby" + QString::number(randomNum) + ".png");
        painter.drawPixmap(ui->createpage->geometry(), backgroundCreatePage);
    }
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
   // JoinGame dialog(this);


     //   QString username = dialog.getUsername();
       // QString gameCode = dialog.getGameCode();

        //qDebug() << "Username:" << username;
        //qDebug() << "Game Code:" << gameCode;

        // Dalja logika za pridruživanje igri...

    ui->stackedWidget->setCurrentWidget(ui->joinpage); // Prikazuje stranicu "joinpage"


}
void MainWindow::on_pushButton_join_clicked()
{

}

void MainWindow::on_pushButton_back_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->firstpage);
}

void MainWindow::on_pushButton_back2_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->firstpage);
}
void MainWindow::openBestPlayers()
{
    BestPlayers dialog(this);
    dialog.exec();
}
QString MainWindow::getUsername() const {
    return ui->usernameLine->text();
}

QString MainWindow::getGameCode() const {
    return ui->codeLine->text();
}



