#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QPainter>
#include "help.h"
#include "newGame.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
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
