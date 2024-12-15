#include "mainwindow.h"
#include "server.h"
#include "client.h"
#include "help.h"
#include "./ui_mainwindow.h"
#include "gameSettings.h"
#include "bestPlayers.h"

#include <QPainter>
#include <QDialog>
#include <QRandomGenerator>
#include <QChar>
#include <QDebug>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , player(new QMediaPlayer(this))
    , audioOutput(new QAudioOutput(this))
    , m_currentMode(nullptr)
    , m_timer(new Timer(0,this))
    , ui(new Ui::MainWindow)
    , m_server(new Server(this))
    , m_isHost(false)
    , m_client(new Client(this))
    , m_isClient(false)

{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentWidget(ui->firstpage);


    connect(ui->pushButton_settings_mw,&QPushButton::clicked,this,&MainWindow::openGameSettings);
    connect(ui->pushButton_bestPlayers_mw, &QPushButton::clicked, this, &MainWindow::openBestPlayers);
    connect(ui->pushButton_help_mw,&QPushButton::clicked,this,&MainWindow::openHelpWindow);
    connect(ui->pushButton_newGame_mw, &QPushButton::clicked, this, &MainWindow::openNewGameWindow);
    connect(ui->pushButton_joinGame_mw, &QPushButton::clicked, this, &MainWindow::openJoinGame);

    //server
    connect(m_client, &Client::connectedToServer, this, &MainWindow::connectedToServer);
    //connect(m_client, &Client::joined, this, &MainWindow::joinedIn);
    connect(m_client, &Client::joinError, this, &MainWindow::joinFailed);
    //connect(m_client, &Client::dataReceived, this, &MainWindow::messageReceived);
    connect(m_client, &Client::disconnectedFromServer, this, &MainWindow::disconnectedFromServer);
    //connect(m_client, &Client::error, this, &MainWindow::error);
    connect(m_client, &Client::playerJoined, this, &MainWindow::joinedIn);
    connect(m_client, &Client::playerLeft, this, &MainWindow::playerLeft);
    //connect(ui->pushButton_join_jr, &QPushButton::clicked, this, &MainWindow::attemptJoin);


    setUpAudio();
    setUpConnections();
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
    if(!ui->line_username_jr->text().isEmpty() && !ui->line_code_jr->text().isEmpty()){
        attemptConnection();
        qDebug() << m_settings.generatedCode();
    }else{
        if(ui->line_username_jr->text().isEmpty()){
            ui->line_username_jr->setPlaceholderText("Korisnicko ime nije uneto!");
            QPalette palette = ui->line_username_jr->palette();
            palette.setColor(QPalette::PlaceholderText, Qt::red);
            ui->line_username_jr->setPalette(palette);
            ui->stackedWidget->setCurrentWidget(ui->joinpage);
        }

        if(ui->line_code_jr->text().isEmpty()){
            ui->line_code_jr->setPlaceholderText("Kod za pristup nije unet!");
            QPalette palette = ui->line_code_jr->palette();
            palette.setColor(QPalette::PlaceholderText, Qt::red);
            ui->line_code_jr->setPalette(palette);
            ui->stackedWidget->setCurrentWidget(ui->joinpage);
        }
    }


}

void MainWindow::on_pushButton_host_cg_clicked()
{
    //ui->stackedWidget->setCurrentWidget(ui->lobby);

     //validacija podataka
     if(!ui->line_username_cg->text().isEmpty() && !ui->line_code_cg->text().isEmpty()){
        m_settings.setUsername(ui->line_username_cg->text());
        m_settings.setGeneratedKey(ui->line_code_cg->text());

        //num of players
        if(ui->radioButton_1v1_cg->isChecked()){
            m_settings.setNumOfPlayers(2);
        }else if(ui->radioButton_2v2_cg->isChecked()){
            m_settings.setNumOfPlayers(4);
        }

        //mode
        if(ui->radioButton_goals_cg->isChecked()){
            m_settings.setGoalLimitMode(ui->spinBox_goals_cg->value());
        }
        if(ui->radioButton_timer_cg->isChecked()){
            m_settings.setTimerMode(ui->spinBox_time_cg->value());
        }

        //startuje server u pozadini
        start_server(2049);

        //host indikator
        m_isHost = true;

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

    if(m_isHost && m_server){
        qDebug() << "Host left the game.";
        m_server->stopServer();
        m_isHost = false;
    }

    ui->stackedWidget->setCurrentWidget(ui->firstpage);
    ui->line_code_cg->clear();
    ui->line_username_cg->clear();
    ui->line_code_jr->clear();
    ui->line_username_jr->clear();
    ui->list_blueTeam_lobby->clear();
    ui->list_redTeam_lobby->clear();
}

void MainWindow::on_pushButton_back_jr_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->firstpage);
    ui->line_code_jr->clear();
    ui->line_username_jr->clear();
}

void MainWindow::on_pushButton_red_lobby_clicked()
{
    QString hUsername=getHostUsername();
    QString username=getPlayerUsername();
    //ako imamo ime igraca znaci zovemo iz jr
    if (!username.isEmpty() && !containsString(ui->list_blueTeam_lobby, username) && !containsString(ui->list_redTeam_lobby, username)){
        ui->list_redTeam_lobby->addItem(username);
        ui->line_username_jr->clear();
    }//ako nemamo ime igraca onda imamo hosta
    else if(username.isEmpty() && !containsString(ui->list_blueTeam_lobby, hUsername) && !containsString(ui->list_redTeam_lobby, hUsername) ){
        ui->list_redTeam_lobby->addItem(hUsername);
        ui->line_username_cg->clear();
    }

}

void MainWindow::on_pushButton_blue_lobby_clicked()
{
    QString hUsername=getHostUsername();
    QString username=getPlayerUsername();
    //ako imamo ime igraca znaci zovemo iz jr
    if (!username.isEmpty() && !containsString(ui->list_blueTeam_lobby, username) && !containsString(ui->list_redTeam_lobby, username)){
        ui->list_blueTeam_lobby->addItem(username);
        ui->line_username_jr->clear();
    }//ako nemamo ime igraca onda imamo hosta
    else if(username.isEmpty() && !containsString(ui->list_blueTeam_lobby, hUsername) && !containsString(ui->list_redTeam_lobby, hUsername) ){
        ui->list_blueTeam_lobby->addItem(hUsername);
        ui->line_username_cg->clear();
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

    m_settings.setGeneratedKey(code);
    ui->line_code_cg->setText(code);
    qDebug() << code;
}

void MainWindow::on_pushButton_back_cg_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->firstpage);
    ui->line_code_cg->clear();
    ui->line_username_cg->clear();
}

void MainWindow::openBestPlayers()
{
    BestPlayers dialog(this);
    dialog.exec();
}

QString MainWindow::getHostUsername() const {
    return ui->line_username_cg->text();
}
QString MainWindow::getPlayerUsername() const {
    return ui->line_username_jr->text();
}

QString MainWindow::getGameCode() const {
    return ui->line_code_cg->text();
}

void MainWindow::start_server(quint16 port){

    if (m_server->startServer(port)) {
        qDebug() << "Server started successfully!";
    } else {
        qDebug() << "Failed to start server.";
    }
}


//server - TODO: razmotriti izmestanje u drugu klasu

void MainWindow::attemptConnection(){
    //const QString username = ui->label_username_jr->text();
    //const QString code = ui->label_code_jr->text();
    m_client->connectToServer(QHostAddress::LocalHost, 2049);

    //validacija
    // if(attemptJoin(username, code)){
    //     m_client->joinGame(username, code);
    //     joinedIn(username);
    //     //dodavanje na listu igraca dodati u ovoj liniji, potom se prelazi u lobby
    //     ui->stackedWidget->setCurrentWidget(ui->lobby);
    // }else{ ako validacija ne uspe, prekini konekciju
    //     m_client->disconnectFromServer();
    //     return;
    // }
}

bool MainWindow::attemptJoin(const QString &username, const QString &code) {
    //m_client->joinGame(username, code);

    //if(code != m_settings.generatedCode()){
    //    joinFailed("Invalid code!");
    //    return false;
    //}else if(isUsernameTaken(m_players, username)){
    //    joinFailed("Username is taken, try another one!");
    //    return false;
    //}else{
    //    return true;
    //}
    return false; //privremeno dok se ne odrad ostalo
}

void MainWindow::joinedIn(const QString &username) {
    qDebug() << "Player " << username << " joined game.";
}

void MainWindow::joinFailed(const QString &reason) {
    qDebug() << "Join failed! Reason: " << reason;
}

void MainWindow::connectedToServer() {
}

void MainWindow::disconnectedFromServer() {
}

void MainWindow::playerLeft(const QString &username){
    m_client->disconnectFromServer();
    qDebug() << "Player " << username << " left the game.";
}

//bool isUsernameTaken(const QList<Player>& players, const QString& username) {
    // Pretraga po QList koristeći std::find_if i lambda funkciju
    //auto it = std::find_if(players.begin(), players.end(), [&username](const Player& player) {
    //    return player.username == username;
    //});

    //return it != players.end(); // Ako je našao, vraća true, inače false
//}

void MainWindow::messageReceived(const QString &sender, const QString &text){} //izvrsava se saki put kada se primi nova poruka od servera
void MainWindow::sendMessage(){} //salje poruku na server



