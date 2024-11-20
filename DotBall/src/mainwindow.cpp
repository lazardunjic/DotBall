#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
 //   this->setStyleSheet("QMainWindow { background-color: #3498db; }");

    this->setStyleSheet(
        "QMainWindow { "
        "background-image: url(:/images/background.jpeg); "
        "background-repeat: no-repeat; "
        "background-position: center; "
        "}"
        );

}

MainWindow::~MainWindow()
{
    delete ui;
}
