#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QPainter>
#include <QResizeEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::resizeEvent(QResizeEvent *event)
{
    // Odnos širine i visine (aspect ratio)
    const double aspectRatio = 16.0 / 9.0;

    QSize newSize = event->size();
    int newWidth = newSize.width();
    int newHeight = static_cast<int>(newWidth / aspectRatio);

    // Ako trenutna visina ne odgovara novom aspektu, prilagodite visinu
    if (newHeight != newSize.height()) {
        this->resize(newWidth, newHeight);
    }

    QMainWindow::resizeEvent(event); // Pozovite osnovni resizeEvent
}
void MainWindow::paintEvent(QPaintEvent *event)
{
    QMainWindow::paintEvent(event); // Poziva originalni paintEvent

    QPainter painter(this);
    QPixmap background(":/images/background.jpeg");
    painter.drawPixmap(this->rect(), background);
}
