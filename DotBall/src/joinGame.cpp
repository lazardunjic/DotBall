#include "joinGame.h"
#include "ui_joinGame.h"

JoinGame::JoinGame(QWidget *parent)
    : QDialog(parent), ui(new Ui::JoinGame) {
    ui->setupUi(this);
    //ui->usernameLineEdit->setEnabled(true);
   // ui->usernameLineEdit->setReadOnly(false); // Omogućava unos

}

JoinGame::~JoinGame() {
    delete ui;
}

QString JoinGame::getUsername() const {
    return ui->usernameLineEdit->text();
}

QString JoinGame::getGameCode() const {
    return ui->gameCodeLineEdit->text();
}
