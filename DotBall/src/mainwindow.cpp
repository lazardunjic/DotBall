#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "gameSettings.h"
#include "bestPlayers.h"
#include <QPainter>
#include <QDialog>
#include "help.h"
#include <QRandomGenerator>
#include <QChar>
#include <QDebug>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), player(new QMediaPlayer(this)), audioOutput(new QAudioOutput(this)), m_currentMode(nullptr), m_timer(new Timer(0,this)),m_lobbyWindow(new LobbyWindow(this))
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentWidget(ui->firstpage);

    setUpAudio();
    setUpConnections();


    m_lobbyWindow = qobject_cast<LobbyWindow*>(ui->lobby);

    if (!m_lobbyWindow) {
        qDebug() << "Failed to cast QWidget to LobbyWindow";
    }

}

MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::setUpAudio() {
    player->setAudioOutput(audioOutput);
    player->setSource(QUrl("qrc:/sounds/AylexEnergizer.mp3"));
    audioOutput->setVolume(0.3); // 30% jačina zvuka
    player->play();
}

void MainWindow::setUpConnections() {
    connect(ui->pushButton_settings_mw,&QPushButton::clicked,this,&MainWindow::openGameSettings);
    connect(ui->pushButton_bestPlayers_mw, &QPushButton::clicked, this, &MainWindow::openBestPlayers);
    connect(ui->pushButton_help_mw,&QPushButton::clicked,this,&MainWindow::openHelpWindow);
    connect(ui->pushButton_newGame_mw, &QPushButton::clicked, this, &MainWindow::openNewGameWindow);
    connect(ui->pushButton_joinGame_mw, &QPushButton::clicked, this, &MainWindow::openJoinGame);
    connect(m_timer, &Timer::timeUpdated, this, &MainWindow::updateTimerDisplay);
    connect(m_timer, &Timer::timeOver, this, &MainWindow::handleGameOver);
    connect(m_lobbyWindow, &LobbyWindow::gameReady, this, &MainWindow::onGameReady);
    connect(ui->radioButton_goals_cg,&QRadioButton::clicked,this,&MainWindow::onRadioButtonGoals);
    connect(ui->radioButton_timer_cg,&QRadioButton::clicked,this,&MainWindow::onRadioButtonTimer);

}

void MainWindow::onGameReady()
{
    qDebug() << "Igra je spremna!";

    //cisto za sad neka ostane ovako

   // ui->stackedWidget->setCurrentWidget(ui->gamePage); // Prikazivanje stranice sa igrom
}


void MainWindow::startGame()
{
    // Oslobodi prethodni mod, ako postoji
    if (m_currentMode) {
        delete m_currentMode;
        m_currentMode = nullptr;
    }

    // Proveri koji mod je izabran
    if (ui->radioButton_timer_cg->isChecked()) {
        // Kreiraj Timer mod
        int time = ui->spinBox_time_cg->value(); // Uzmi vreme iz spinbox-a
        m_currentMode = new Timer(time,this);
    } else if (ui->radioButton_goals_cg->isChecked()) {
        // Kreiraj GoalLimit mod
        int goals = ui->spinBox_goals_cg->value(); // Uzmi broj golova iz spinbox-a
        m_currentMode = new GoalLimit(goals,this);
    }

    // Debug informacije
    if (m_currentMode) {
        qDebug() << "Game started in mode:" << m_currentMode->getModeInfo();
    }
}

void MainWindow::updateTimerDisplay(QString time)
{
    // ui->label_timer->setText(time);
    //ovo na terenu da se postavi
}

void MainWindow::handleGameOver()
{
    QMessageBox::information(this, "Game Over", "Time is up!");
    ui->stackedWidget->setCurrentWidget(ui->firstpage); // Vraća korisnika na glavni meni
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
        //  Randomizovana pozadina za "joinpage"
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
void MainWindow::handleMusicToggle(bool musicOn) {
    musicOn ? player->play() : player->pause();

}
void MainWindow::adjustSoundVolume(int intensity) {
    audioOutput->setVolume(static_cast<qreal>(intensity) / 100.0);
}
void MainWindow::openGameSettings() {
    GameSett dialog(this);

    connect(&dialog, &GameSett::musicToggled, this, &MainWindow::handleMusicToggle);
    connect(&dialog, &GameSett::soundIntensityChanged, this, &MainWindow::adjustSoundVolume);

    dialog.exec();
}

void MainWindow::openJoinGame() {

    ui->stackedWidget->setCurrentWidget(ui->joinpage); // Prikazuje stranicu "joinpage"

}

void MainWindow::on_pushButton_join_jr_clicked()
{

         if(ui->line_username_jr->text().isEmpty()){
             ui->line_username_jr->setPlaceholderText("Korisnicko ime nije uneto!");
             QPalette palette = ui->line_username_jr->palette();
             palette.setColor(QPalette::PlaceholderText, Qt::red);
             ui->line_username_jr->setPalette(palette);
             ui->stackedWidget->setCurrentWidget(ui->joinpage);
         }
        else if(ui->line_code_jr->text().isEmpty()){
             ui->line_code_jr->setPlaceholderText("Kod za pristup nije unet!");
             QPalette palette = ui->line_code_jr->palette();
             palette.setColor(QPalette::PlaceholderText, Qt::red);
             ui->line_code_jr->setPalette(palette);
             ui->stackedWidget->setCurrentWidget(ui->joinpage);
         }
         else{
             ui->stackedWidget->setCurrentWidget(ui->lobby);

         }


}

void MainWindow::on_pushButton_host_cg_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->lobby);

     //validacija podataka
     if(!ui->line_username_cg->text().isEmpty() && !ui->line_code_cg->text().isEmpty()){
        m_settings.setUsername(ui->line_username_cg->text());

        //num of players
        if(ui->radioButton_1v1_cg->isChecked()){
            m_settings.setNumOfPlayers(1);
            m_lobbyWindow->setMaxPlayersPerTeam(1);
        }else if(ui->radioButton_2v2_cg->isChecked()){
            m_settings.setNumOfPlayers(2);
            m_lobbyWindow->setMaxPlayersPerTeam(2);
        }

        //mode
        if(ui->radioButton_goals_cg->isChecked()){
            m_settings.setGoalLimitMode(ui->spinBox_goals_cg->value());
        }
        if(ui->radioButton_timer_cg->isChecked()){
            m_settings.setTimerMode(ui->spinBox_time_cg->value());
        }
         ui->stackedWidget->setCurrentWidget(ui->lobby);

     }else{
         if(ui->line_username_cg->text().isEmpty()){
             ui->line_username_cg->setPlaceholderText("Korisnicko ime nije uneto!");
             QPalette palette = ui->line_username_cg->palette();
             palette.setColor(QPalette::PlaceholderText, Qt::red);
             ui->line_username_cg->setPalette(palette);
             ui->stackedWidget->setCurrentWidget(ui->createpage);
         }

         if(ui->line_code_cg->text().isEmpty()){
             ui->line_code_cg->setPlaceholderText("Kod za pristup nije generisan!");
             QPalette palette = ui->line_code_cg->palette();
             palette.setColor(QPalette::PlaceholderText, Qt::red);
             ui->line_code_cg->setPalette(palette);
             ui->stackedWidget->setCurrentWidget(ui->createpage);
         }
     }


}

void MainWindow::on_pushButton_leave_lobby_clicked(){

    m_lobbyWindow->clearLobby();
    ui->line_code_jr->clear();
    ui->line_username_jr->clear();
    ui->line_code_cg->clear();
    ui->line_username_cg->clear();

    ui->stackedWidget->setCurrentWidget(ui->firstpage);

}

void MainWindow::on_pushButton_back_jr_clicked()
{
    ui->line_code_jr->clear();
    ui->line_username_jr->clear();
    ui->stackedWidget->setCurrentWidget(ui->firstpage);

}

void MainWindow::on_pushButton_back_cg_clicked()
{
    ui->line_code_cg->clear();
    ui->line_username_cg->clear();
    ui->stackedWidget->setCurrentWidget(ui->firstpage);

}


void MainWindow::on_pushButton_red_lobby_clicked()
{
    QString hostName=m_settings.username();
    QString playerName = getPlayerUsername();
    if (!playerName.isEmpty()) {
        if(m_lobbyWindow->addPlayerToRedTeam(playerName))
            ui->list_redTeam_lobby->addItem(playerName);

    }
    else{//onda je host
        if(m_lobbyWindow->addPlayerToRedTeam(hostName)) //ako je dodat u listu, dodaj ga u listvidzet u lobiju
            ui->list_redTeam_lobby->addItem(hostName);
    }
}

void MainWindow::on_pushButton_blue_lobby_clicked()
{
    QString hostName=m_settings.username();
    QString playerName = getPlayerUsername();

    if (!playerName.isEmpty()) {
        if(m_lobbyWindow->addPlayerToBlueTeam(playerName))
            ui->list_blueTeam_lobby->addItem(playerName);

    }
    else{//onda je host
        if(m_lobbyWindow->addPlayerToBlueTeam(hostName)) //ako je dodat u listu, dodaj ga u listvidzet u lobiju
            ui->list_blueTeam_lobby->addItem(hostName);
    }
}


void MainWindow::on_pushButton_createCode_cg_clicked()
{
    QString code;
    QString allowedChars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

    // Dužina generisanog koda
    const int codeLength = 6;

    for (int i = 0; i < codeLength; ++i) {
        int index = QRandomGenerator::global()->bounded(allowedChars.length());
        code.append(allowedChars[index]);
    }

    m_settings.setGeneratedKey(code);
    ui->line_code_cg->setText(code);

}

void MainWindow::openBestPlayers()
{
    BestPlayers dialog(this);
    dialog.exec();
}


QString MainWindow::getPlayerUsername() const {
    return ui->line_username_jr->text();
}

QString MainWindow::getGameCode() const {
    return ui->line_code_cg->text();
}

void MainWindow::onRadioButtonTimer(bool checked)
{
    if (checked) {
        ui->spinBox_time_cg->setEnabled(true); //
    } else {
        ui->spinBox_time_cg->setEnabled(false); //
    }
}
void MainWindow::onRadioButtonGoals(bool checked)
{
    if (checked) {
        ui->spinBox_goals_cg->setEnabled(true); // Omogućava spinbox ako je radio dugme selektovano
    } else {
        ui->spinBox_goals_cg->setEnabled(false); // Onemogućava spinbox ako radio dugme nije selektovano
    }
}








