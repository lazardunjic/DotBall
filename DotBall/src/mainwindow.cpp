#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "gameSettings.h"
#include "bestPlayers.h"
#include <QPainter>
#include <QDialog>
#include "help.h"
#include <QRandomGenerator>
#include <QChar>
#include "newGame.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentWidget(ui->firstpage);

    connect(ui->pushButton_settings_mw,&QPushButton::clicked,this,&MainWindow::openGameSettings);
    connect(ui->pushButton_bestPlayers_mw, &QPushButton::clicked, this, &MainWindow::openBestPlayers);
    connect(ui->pushButton_help_mw,&QPushButton::clicked,this,&MainWindow::openHelpWindow);
    connect(ui->pushButton_newGame_mw, &QPushButton::clicked, this, &MainWindow::openNewGameWindow);
    connect(ui->pushButton_joinGame_mw, &QPushButton::clicked, this, &MainWindow::openJoinGame);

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
    }else if (ui->stackedWidget->currentWidget() == ui->lobby) {
        QPixmap backgroundLobby(":/images/lobby1.png");
        painter.drawPixmap(ui->createpage->geometry(), backgroundLobby);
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

    ui->stackedWidget->setCurrentWidget(ui->joinpage); // Prikazuje stranicu "joinpage"


}
void MainWindow::on_pushButton_join_jr_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->lobby);

}
void MainWindow::on_pushButton_host_cg_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->lobby);

}
void MainWindow::on_pushButton_leave_lobby_clicked(){
    ui->stackedWidget->setCurrentWidget(ui->firstpage);

}

void MainWindow::on_pushButton_back_jr_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->firstpage);
}
void MainWindow::on_pushButton_red_lobby_clicked()
{
    //iz join page dodavanje u crveni tim ako vec taj username nije dodat u neki tim
    QString username=getUsername();
    if (!username.isEmpty() && !containsString(ui->list_blueTeam_lobby, username) && !containsString(ui->list_redTeam_lobby, username)){
        ui->list_redTeam_lobby->addItem(username);
    }
    else{
        //ne moze da se unese,mozda dodam nesto neka poruka da izadje
    }

}
void MainWindow::on_pushButton_blue_lobby_clicked()
{
    //iz join page dodavanje u plavi tim ako vec taj username nije dodat u neki tim
    QString username=getUsername();
    if (!username.isEmpty() && !containsString(ui->list_blueTeam_lobby, username) && !containsString(ui->list_redTeam_lobby, username)){
        ui->list_blueTeam_lobby->addItem(username);
    }
    else{
        //ne moze da se unese,mozda dodam nesto neka poruka da izadje
    }
}
bool MainWindow::containsString(QListWidget* listWidget, const QString& searchString) {
    for (int i = 0; i < listWidget->count(); ++i) {
        QListWidgetItem* item = listWidget->item(i);
        if (item->text() == searchString) {
            return true; // Pronađen string
        }
    }
    return false; // String nije pronađen
}
void MainWindow::on_pushButton_createCode_cg_clicked()
{
    QString code;
    QString allowedChars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789abcdefghijklmnopqrstuwxyz";

    // Dužina generisanog koda
    const int codeLength = 6;

    for (int i = 0; i < codeLength; ++i) {
        int index = QRandomGenerator::global()->bounded(allowedChars.length());
        code.append(allowedChars[index]);
    }


    ui->line_code_cg->setText(code);
}


void MainWindow::on_pushButton_back_cg_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->firstpage);
}
void MainWindow::openBestPlayers()
{
    BestPlayers dialog(this);
    dialog.exec();
}
QString MainWindow::getUsername() const {
    return ui->line_username_cg->text();
}

QString MainWindow::getGameCode() const {
    return ui->line_code_cg->text();
}



