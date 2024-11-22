#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "gameSettings.h"
#include <QPainter>
#include <QDialog>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->pushButton_settings,&QPushButton::clicked,this,&MainWindow::openGameSettings);
}

MainWindow::~MainWindow()
{
    delete ui;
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


    // Pokaži prozor i sačekaj rezultat
    if (dialog.exec() == QDialog::Accepted) {
        int intensity = dialog.getSoundIntensity();
        bool music = dialog.isMusicOn();

        // Iskoristi ove vrednosti u aplikaciji
        qDebug() << "Sound Intensity:" << intensity;
        qDebug() << "Music On:" << music;
    }
}
