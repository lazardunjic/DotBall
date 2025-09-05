#include "mainwindow.h"
#include "server.h"
#include "client.h"
#include "help.h"
#include "./ui_mainwindow.h"
#include "gameSettings.h"
#include "bestPlayers.h"
#include "game.h"
#include "timermode.h"
#include "goallimit.h"

#include <QPainter>
#include <QDialog>
#include <QRandomGenerator>
#include <QChar>
#include <QDebug>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QMessageBox>
#include <QJsonArray>
#include <QSoundEffect>
#include <QGraphicsView>
#include <QClipboard>
#include <QGuiApplication>
#include <QDesktopServices>
#include <QUrl>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , player(new QMediaPlayer(this))  /// curenje memorije zbog biblioteke QMediaPlayer
    , audioOutput(new QAudioOutput(this)) /// curenje memorije zbog biblioteke QMediaPlayer
    , m_server(new Server(this))
    , m_isHost(false)
    , m_client(new Client(this))
    , m_isClient(false)
    , m_hostRed(false)
    , m_clientReadyFlag(false)
    ,m_bestPlayers(new BestPlayers(this))


{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentWidget(ui->firstpage);

    m_server->loadLeaderboard();

    setUpAudio();
    setUpConnections();

    m_lobbyWindow = qobject_cast<LobbyWindow*>(ui->lobby);

    if (!m_lobbyWindow) {
        qDebug() << "Failed to cast QWidget to LobbyWindow";
    }

    connect(m_lobbyWindow, &LobbyWindow::playerSelectedTeam, this, &MainWindow::onPlayerSelectedTeam);
    connect(m_lobbyWindow, &LobbyWindow::playerLeftTeam, this, &MainWindow::onPlayerLeftTeam);

    connect(m_server, &Server::lobbyUpdated, this, &MainWindow::onLobbyChanged);
    connect(m_client, &Client::lobbyUpdated, this, &MainWindow::onLobbyChanged);

    connect(m_lobbyWindow, &LobbyWindow::gameReady, this, &MainWindow::onGameReady);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setUpAudio() {
    player->setAudioOutput(audioOutput);
    player->setSource(QUrl("qrc:/sounds/AylexEnergizer.mp3"));
    audioOutput->setVolume(0.3);
    player->play();
}

void MainWindow::setUpConnections() {
    connect(ui->pushButton_settings_mw,&QPushButton::clicked,this,&MainWindow::openGameSettings);
    connect(ui->pushButton_bestPlayers_mw, &QPushButton::clicked, this, &MainWindow::openBestPlayers);
    connect(ui->pushButton_help_mw,&QPushButton::clicked,this,&MainWindow::openHelpWindow);
    connect(ui->pushButton_newGame_mw, &QPushButton::clicked, this, &MainWindow::openNewGameWindow);
    connect(ui->pushButton_joinGame_mw, &QPushButton::clicked, this, &MainWindow::openJoinGame);
    connect(ui->pushButton_red_lobby, &QPushButton::clicked, this, &MainWindow::handleRedLobbyClicked);
    connect(ui->pushButton_blue_lobby, &QPushButton::clicked, this, &MainWindow::handleBlueLobbyClicked);
    connect(ui->pushButton_createCode_cg, &QPushButton::clicked, this, &MainWindow::handleCreateCodeClicked);
    connect(ui->pushButton_join_jr, &QPushButton::clicked, this, &MainWindow::handleJoinRoomClicked);
    connect(ui->pushButton_back_jr, &QPushButton::clicked, this, &MainWindow::handleJoinBackClicked);
    connect(ui->pushButton_back_cg, &QPushButton::clicked, this, &MainWindow::handleCreateBackClicked);
    connect(ui->pushButton_host_cg, &QPushButton::clicked, this, &MainWindow::handleHostClicked);
    connect(ui->pushButton_leave_lobby,&QPushButton::clicked,this, &MainWindow::handleLeaveLobbyClicked);
    connect(ui->pushButton_leave_blue, &QPushButton::clicked, this, &MainWindow::handleLeaveBlue);
    connect(ui->pushButton_leave_red, &QPushButton::clicked, this, &MainWindow::handleLeaveRed);

    connect(ui->radioButton_goals_cg,&QRadioButton::clicked,this,&MainWindow::onRadioButtonGoals);
    connect(ui->radioButton_timer_cg,&QRadioButton::clicked,this,&MainWindow::onRadioButtonTimer);

    //server
    connect(m_server, &Server::playerJoined, this, &MainWindow::joinedIn);
    connect(m_server, &Server::playerLeftGame, this, &MainWindow::playerLeft);
    connect(m_client, &Client::playerJoined, this, &MainWindow::joinedIn);
    connect(m_client, &Client::joinError, this, &MainWindow::joinFailed);
    connect(m_client, &Client::hostLeft, this, &MainWindow::onHostLeft);
    connect(m_client, &Client::playerLeftGame, this, &MainWindow::playerLeft);
    connect(m_client, &Client::setReadyFlag, this, [this]() { m_clientReadyFlag = true; });
    connect(m_server, &Server::leaderboardUpdated,m_bestPlayers, &BestPlayers::setLeaderboard);
    connect(m_client, &Client::leaderboardReceived,m_bestPlayers, &BestPlayers::setLeaderboard, Qt::QueuedConnection);


    connect(ui->pushButton_ready_lobby, &QPushButton::clicked, this, [this]() {
        if (m_isHost) {
            onGameReady();
        } else if (m_isClient) {
            m_client->sendReadySignal();
            if(m_clientReadyFlag)
                onGameReady();
        }
    });
}

void MainWindow::onGameReady()
{
    gameOver = false;
    if(m_isHost){
        if(!m_lobbyWindow->getRedTeam().empty() && m_settings.username() == m_lobbyWindow->getRedTeam()[0])
            m_hostRed = true;

        m_server->gameReady();
    }
    else{
        if(!m_lobbyWindow->getRedTeam().empty() && m_settings.username() != m_lobbyWindow->getRedTeam()[0])
            m_hostRed = true;
    }

    this->setFixedSize(1260,720);

    if(m_game != nullptr){
        disconnect(m_game, &Game::gameOver, this, &MainWindow::handleGameOver);
        delete m_game;
        m_game = nullptr;
    }

    QString m_redPlayerUsername = m_lobbyWindow->getRedTeam().isEmpty() ? "" : m_lobbyWindow->getRedTeam()[0];
    QString m_bluePlayerUsername = m_lobbyWindow->getBlueTeam().isEmpty() ? "" : m_lobbyWindow->getBlueTeam()[0];

    m_game = new Game(&m_settings, m_isHost, m_hostRed, m_server, m_client, m_redPlayerUsername, m_bluePlayerUsername);

    connect(m_game, &Game::gameOver, this, &MainWindow::handleGameOver);
    connect(m_game, &Game::winnerDecided, this, &MainWindow::handleWinner);

    ui->graphicsView->setScene(m_game->field());
    ui->graphicsView->setRenderHint(QPainter::Antialiasing);
    ui->graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    ui->stackedWidget->setFixedSize(1260,730);

    ui->stackedWidget->setCurrentWidget(ui->gamewidget);

    if (auto timerMode = dynamic_cast<TimerMode*>(m_settings.getMode())){
        connect(timerMode, &TimerMode::timeUpdated, this, &MainWindow::updateTimerDisplay);
        QTimer::singleShot(100, timerMode, &TimerMode::start); // kratko odlaganje
    }

    else if(auto goalLimitMode = dynamic_cast<GoalLimitMode*>(m_settings.getMode())){
        m_game->field()->setTimerText("13:12");
    }

    if (!m_isHost) {
        m_settings = m_client->getSettings(); // pokupi setovanja koja je server poslao
    }
}

void MainWindow::updateTimerDisplay(QString time)
{
    m_game->field()->setTimerText(time);
    //ovo na terenu da se postavi
}
void MainWindow :: handleWinner(const QString winner){
    m_server->updateLeaderboard(winner);


}

void MainWindow::handleGameOver(int goalsPN1, int goalsPN2)
{
    gameOver = true;
    QString winnerText;
    if (goalsPN2 > goalsPN1) {
        winnerText = "🏆 Blue Player Wins!";
    } else if (goalsPN2 < goalsPN1) {
        winnerText = "🏆 Red Player Wins!";
    } else {
        winnerText = "🤝 It's a Draw!";
    }

    m_lobbyWindow->clearLobby();
    ui->list_redTeam_lobby->clear();
    ui->list_blueTeam_lobby->clear();

    QString shareLink = "https://gitlab.com/matf-bg-ac-rs/course-rs/projects-2024-2025/DotBall";

    QDialog dialog(this);
    dialog.setWindowTitle("Game Over");
    dialog.setFixedSize(420, 300);
    dialog.setStyleSheet("QDialog { background-color: #2c3e50; border-radius: 15px; }");

    QVBoxLayout *layout = new QVBoxLayout(&dialog);

    QLabel *title = new QLabel("<h1 style='color:white; margin-top:15px;'>Game Over</h1>");
    title->setAlignment(Qt::AlignCenter);

    QLabel *winnerLabel = new QLabel(QString("<h2 style='color:#FFD700; font-size:22px;'>%1</h2>").arg(winnerText));
    winnerLabel->setAlignment(Qt::AlignCenter);

    QPushButton *okButton = new QPushButton("✔ OK");
    okButton->setStyleSheet(
        "QPushButton { background-color: #3498db; color: white; font-size: 18px; "
        "border-radius: 10px; padding: 10px 20px; } "
        "QPushButton:hover { background-color: #2980b9; }"
        );

    QPushButton *shareButton = new QPushButton("🔗 Share");
    shareButton->setStyleSheet(
        "QPushButton { background-color: #27ae60; color: white; font-size: 18px; "
        "border-radius: 10px; padding: 10px 20px; } "
        "QPushButton:hover { background-color: #1e8449; }"
        );

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(shareButton);

    connect(okButton, &QPushButton::clicked, &dialog, &QDialog::accept);

    connect(shareButton, &QPushButton::clicked, [&]() {
        QClipboard *clipboard = QGuiApplication::clipboard();
        clipboard->setText(shareLink);

        QLabel *toast = new QLabel(&dialog);
        toast->setText("Game link copied!");
        toast->setStyleSheet("background-color: #2c3e50; color: white; padding: 10px; border-radius: 15px;");
        toast->setAlignment(Qt::AlignCenter);

        toast->setGeometry(dialog.width()/2 - 100, dialog.height()/2 - 25, 200, 50);
        toast->setWindowFlags(Qt::ToolTip);
        toast->show();

        // Sakrij nakon 2 sekunde
        QTimer::singleShot(2000, toast, &QWidget::close);

        //  QDesktopServices::openUrl(QUrl(shareLink)); ovo je ako hocemo da nam se odmah otvori
    });

    layout->addWidget(title);
    layout->addWidget(winnerLabel);
    layout->addSpacing(25);
    layout->addLayout(buttonLayout);

    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(&dialog);
    dialog.setGraphicsEffect(effect);
    QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
    animation->setDuration(500);
    animation->setStartValue(0.0);
    animation->setEndValue(1.0);
    animation->start(QAbstractAnimation::DeleteWhenStopped);


    dialog.exec();

    clearInput();

    this->setFixedSize(1100,800);
    ui->stackedWidget->setFixedSize(1100,800);
    ui->stackedWidget->setCurrentWidget(ui->firstpage);


    if (!m_isHost) {
        connect(m_client, &Client::readyToCloseConnection, this, [this]() {
            m_client->disconnectFromServer();
        });
    }

    if (m_isHost && m_server) {
        QTimer::singleShot(200, this, [this]() {
            m_server->stopServer();
            m_isHost = false;
        });


    }

}


void MainWindow::openHelpWindow(){
    Help helpWindow(this);
    helpWindow.exec();
}

void MainWindow::openNewGameWindow(){
    ui->stackedWidget->setCurrentWidget(ui->createpage);

}

void MainWindow::backToMainMenu()
{
    ui->stackedWidget->setCurrentWidget(ui->firstpage);
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    QMainWindow::paintEvent(event);

    QPainter painter(this);

    QPixmap background(":/images/background.jpeg");
    painter.drawPixmap(this->rect(), background);

    if (ui->stackedWidget->currentWidget() == ui->joinpage) {
        int randomNum = QRandomGenerator::global()->bounded(2) + 1;
        QPixmap backgroundJoinPage(":/images/lobby" + QString::number(randomNum) + ".png");
        painter.drawPixmap(ui->joinpage->geometry(), backgroundJoinPage);

    } else if (ui->stackedWidget->currentWidget() == ui->createpage) {
        int randomNum = QRandomGenerator::global()->bounded(2) + 1;
        QPixmap backgroundCreatePage(":/images/lobby" + QString::number(randomNum) + ".png");
        painter.drawPixmap(ui->createpage->geometry(), backgroundCreatePage);

    }else if (ui->stackedWidget->currentWidget() == ui->lobby) {
        QPixmap backgroundLobby(":/images/lobby1.png");
        painter.drawPixmap(ui->lobby->geometry() , backgroundLobby);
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

    ui->stackedWidget->setCurrentWidget(ui->joinpage);
}


void MainWindow::handleJoinRoomClicked(){



    if(!ui->line_username_jr->text().isEmpty() && !ui->line_code_jr->text().isEmpty() && !ui->line_ip_jr->text().isEmpty()){
        attemptConnection();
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
        if(ui->line_ip_jr->text().isEmpty()){
            ui->line_ip_jr->setPlaceholderText("Ip Adresa nije uneta!");
            QPalette palette = ui->line_ip_jr->palette();
            palette.setColor(QPalette::PlaceholderText, Qt::red);
            ui->line_ip_jr->setPalette(palette);
            ui->stackedWidget->setCurrentWidget(ui->joinpage);
        }
    }

    m_settings.setUsername(ui->line_username_jr->text());

    m_isClient = true;
}

void MainWindow::handleHostClicked()
{
    if(!ui->line_username_cg->text().isEmpty() && !ui->line_code_cg->text().isEmpty()){

        QString hostUsername = ui->line_username_cg->text();
        m_settings.setUsername(hostUsername);
        m_settings.setGeneratedKey(ui->line_code_cg->text());
        m_settings.setNumOfPlayers(2);
        m_lobbyWindow->setMaxPlayersPerTeam(1);

        m_server->setSettings(m_settings);
        start_server(2049);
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

    if(ui->radioButton_timer_cg->isChecked()){
        int minutes = ui->spinBox_time_cg->value();
        m_settings.setTimerMode(minutes * 60);
    }
    else if(ui->radioButton_goals_cg->isChecked()){
        int goals = ui->spinBox_goals_cg->value();
        m_settings.setGoalLimitMode(goals);
    }
}

void MainWindow::handleLeaveLobbyClicked(){
    if(m_isHost && m_server){
        m_server->notifyHostLeft();
        m_server->stopServer();
        m_isHost = false;
        clearInput();

        m_lobbyWindow->clearLobby();
        ui->list_redTeam_lobby->clear();
        ui->list_blueTeam_lobby->clear();

        ui->stackedWidget->setCurrentWidget(ui->firstpage);
    }else{
        QString username = ui->line_username_jr->text();
        QString team;
        clearInput();

        if(m_lobbyWindow->getRedTeam().contains(username)){
            removeListItem(ui->list_redTeam_lobby, username);
            m_lobbyWindow->removePlayer(username);
            team = "red";
        }else if(m_lobbyWindow->getBlueTeam().contains(username)){
            removeListItem(ui->list_blueTeam_lobby, username);
            m_lobbyWindow->removePlayer(username);
            team = "blue";
        }

        m_client->leaveGame(username, team);

        ui->stackedWidget->setCurrentWidget(ui->firstpage);
    }
}

void MainWindow::removeListItem(QListWidget *listWidget, const QString &text)
{
    QList<QListWidgetItem *> items = listWidget->findItems(text, Qt::MatchExactly);
    if (!items.isEmpty()) {
        delete listWidget->takeItem(listWidget->row(items.first()));
    }
}

void MainWindow::handleJoinBackClicked()
{
    clearInput();
    ui->stackedWidget->setCurrentWidget(ui->firstpage);

}

void MainWindow::handleCreateBackClicked()
{
    clearInput();
    ui->stackedWidget->setCurrentWidget(ui->firstpage);

}

void MainWindow::handleRedLobbyClicked()
{
    if (!m_isHost) {
        QString playerName = getPlayerUsername();

        if(m_lobbyWindow->addPlayerToRedTeam(playerName))
            ui->list_redTeam_lobby->addItem(playerName);

    }else {
        QString hostName = m_settings.username();
        if(m_lobbyWindow->addPlayerToRedTeam(hostName))
            ui->list_redTeam_lobby->addItem(hostName);

    }
}

void MainWindow::handleBlueLobbyClicked()
{
    if (!m_isHost) {
        QString playerName = getPlayerUsername();

        if(m_lobbyWindow->addPlayerToBlueTeam(playerName))
            ui->list_blueTeam_lobby->addItem(playerName);

    }else {
        QString hostName = m_settings.username();

        if(m_lobbyWindow->addPlayerToBlueTeam(hostName))
            ui->list_blueTeam_lobby->addItem(hostName);

    }
}

void MainWindow::handleLeaveRed() {
    if (!m_isHost) {
        QString playerName = getPlayerUsername();

        if(m_lobbyWindow->getRedTeam().contains(playerName) && m_lobbyWindow->removePlayer(playerName))
            removeListItem(ui->list_redTeam_lobby, playerName);

    }else {
        QString hostName = m_settings.username();

        if(m_lobbyWindow->getRedTeam().contains(hostName) && m_lobbyWindow->removePlayer(hostName))
            removeListItem(ui->list_redTeam_lobby, hostName);
    }
}

void MainWindow::handleLeaveBlue(){
    if (!m_isHost) {
        QString playerName = getPlayerUsername();

        if(m_lobbyWindow->getBlueTeam().contains(playerName) && m_lobbyWindow->removePlayer(playerName))
            removeListItem(ui->list_blueTeam_lobby, playerName);

    }else {
        QString hostName = m_settings.username();

        if(m_lobbyWindow->getBlueTeam().contains(hostName) && m_lobbyWindow->removePlayer(hostName))
            removeListItem(ui->list_blueTeam_lobby, hostName);
    }
}

void MainWindow::handleCreateCodeClicked()
{
    QString code;
    QString allowedChars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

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

        if(!m_bestPlayers) return;

        if(!gameOver){
        QList<QPair<QString,int>> lb = m_server->getLeaderboard();

        m_bestPlayers->setLeaderboard(lb);
        }
        m_bestPlayers->show();
        m_bestPlayers->raise();
        m_bestPlayers->activateWindow();

}

QString MainWindow::getPlayerUsername() const {
    return ui->line_username_jr->text();
}

QString MainWindow::getGameCode() const {
    return ui->line_code_cg->text();
}

void MainWindow::onLobbyChanged(const QList<QString> &redTeam, const QList<QString> &blueTeam) {
    m_lobbyWindow->updateLobbyFromServer(redTeam,blueTeam);
    syncTeamLists(redTeam, blueTeam);
}

void MainWindow::onLobbyChangedClient(const QList<QString> &redTeam, const QList<QString> &blueTeam) {
    m_lobbyWindow->updateLobbyFromServer(redTeam,blueTeam);
    syncTeamLists(redTeam, blueTeam);
}

void MainWindow::onPlayerSelectedTeam(const QString &username, const QString &team){
    QList<QString> red = m_lobbyWindow->getRedTeam();
    QList<QString> blue = m_lobbyWindow->getBlueTeam();

    if(m_isHost){
        m_server->updateLobby(red, blue, "host", nullptr);
    }else{
        QJsonObject request;
        request["type"] = "team_selection";
        request["username"] = username;
        request["team"] = team;

        QJsonArray redArray;
        for (const QString &player : red) {
            redArray.append(player);
        }

        QJsonArray blueArray;
        for (const QString &player : blue) {
            blueArray.append(player);
        }

        request["redTeam"] = redArray;
        request["blueTeam"] = blueArray;

        m_client->sendData(request);
    }


}

void MainWindow::onPlayerLeftTeam(const QString &username, const QString &team){
    QList<QString> red = m_lobbyWindow->getRedTeam();
    QList<QString> blue = m_lobbyWindow->getBlueTeam();

    if(m_isHost){
        m_server->updateLobby(red, blue, "host", nullptr);
    }else{
        QJsonObject request;
        request["type"] = "remove_from_team";
        request["username"] = username;
        request["team"] = team;

        QJsonArray redArray;
        for (const QString &player : red) {
            redArray.append(player);
        }

        QJsonArray blueArray;
        for (const QString &player : blue) {
            blueArray.append(player);
        }

        request["redTeam"] = redArray;
        request["blueTeam"] = blueArray;

        m_client->sendData(request);
    }
}

void MainWindow::onHostLeft() {
    clearInput();

    m_lobbyWindow->clearLobby();
    ui->list_redTeam_lobby->clear();
    ui->list_blueTeam_lobby->clear();

    ui->stackedWidget->setCurrentWidget(ui->firstpage);
}

void MainWindow::start_server(quint16 port){

    if (m_server->startServer(port)) {
        qDebug() << "Server started successfully!";
    } else {
        qDebug() << "Failed to start server.";
    }
}

void MainWindow::attemptConnection(){
    const QString username = ui->line_username_jr->text();
    const QString code = ui->line_code_jr->text();

    // m_client->connectToServer(QHostAddress::LocalHost, 2049);

    QString ipAddressStr = ui->line_ip_jr->text(); // QLineEdit za unos IP adrese
    QHostAddress serverAddress(ipAddressStr);
    m_client->connectToServer(serverAddress, 2049);

    if(attemptJoin(username, code)){
        ui->stackedWidget->setCurrentWidget(ui->lobby);
    }else{
        m_client->disconnectFromServer();
        return;
    }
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


bool MainWindow::attemptJoin(const QString &username, const QString &code) {
    m_client->joinGame(username, code);

    QEventLoop loop;
    connect(m_client, &Client::joinedStatusChanged, &loop, &QEventLoop::quit);
    loop.exec();

    if (m_client->getJoinedStatus()) {
        return true;
    } else {
        return false;
    }
}

void MainWindow::joinedIn(const QString &username){

    if(!m_isHost){
        m_lobbyWindow->setMaxPlayersPerTeam(m_settings.numOfPlayers());
    }
}

void MainWindow::joinFailed(const QString &reason) {
    qDebug() << "Join failed! Reason: " << reason;
}

void MainWindow::playerLeft(const QString &username, const QString &team){
    if(team == "red")
        removeListItem(ui->list_redTeam_lobby, username);
    else if(team == "blue")
        removeListItem(ui->list_blueTeam_lobby, username);
}

void MainWindow::syncTeamLists(const QList<QString> &redTeam, const QList<QString> &blueTeam) {
    ui->list_redTeam_lobby->clear();
    ui->list_blueTeam_lobby->clear();

    for (const QString& player : redTeam) {
        ui->list_redTeam_lobby->addItem(player);
    }

    for (const QString& player : blueTeam) {
        ui->list_blueTeam_lobby->addItem(player);
    }
}
void MainWindow::clearInput(){

    ui->line_code_jr->clear();
    ui->line_username_jr->clear();
    ui->line_code_cg->clear();
    ui->line_username_cg->clear();
    ui->line_ip_jr->clear();

}
