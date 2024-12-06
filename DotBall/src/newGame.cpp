#include "newGame.h"

#include "ui_newGame.h"

#include <QRandomGenerator>

NewGame::NewGame(QWidget *parent) : QDialog(parent), ui(new Ui::NewGame) {
    ui->setupUi(this);

    ui->spinBox_time->setEnabled(false);
    ui->spinBox_goals->setEnabled(false);
    ui->line_code->setEnabled(false);

    //dugmici
    connect(ui->pushButton_host, &QPushButton::clicked, this, &NewGame::onHostGame);
    connect(ui->pushButton_createCode, &QPushButton::clicked, this, &NewGame :: onCreateCode);
    connect(ui->pushButton_back, &QPushButton::clicked, this, &NewGame :: onBack);
}



NewGame::~NewGame() {
    delete ui;  // Oslobađa memoriju
}

QString NewGame::generateRandomCode(int len)
{
    const QString possibleChars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    QString randomCode;
    QRandomGenerator gen;

    for (int i = 0; i < len; i++) {
        int index = gen.bounded(possibleChars.length());
        randomCode.append(possibleChars.at(index));
    }

    return randomCode;
}

void NewGame::onHostGame()
{
    //username
    m_settings.setUsername(ui->line_username->text());

    //num of players
    if(ui->button_1v1->isChecked()){
        m_settings.setNumOfPlayers(2);
    }else if(ui->button_2v2->isChecked()){
        m_settings.setNumOfPlayers(4);
    }

    //mode
    if(ui->button_goals->isChecked()){
        m_settings.setGoalLimitMode(ui->spinBox_goals->value());
    }
    if(ui->button_timer->isChecked()){
        m_settings.setTimerMode(ui->spinBox_time->value());
    }

    // color
    if(ui->radioButton_colorRed->isChecked()){
        m_settings.setTeamColor(QColor(Qt::red));
    }else if(ui->radioButton_colorBlue->isChecked()){
        m_settings.setTeamColor(QColor(Qt::blue));
    }


    //validacija unetih podataka

    if(!ui->line_username->text().isEmpty()){
        QMessageBox::warning(this, "Error", "You must enter your username before you start the game.");
    }

    else if(!ui->line_code->text().isEmpty()){
        QMessageBox::warning(this, "Error", "You must generate code before you start the game.");
    }
    else{
        accept();
    }

}

void NewGame::onCreateCode()
{
    QString tmpCode = generateRandomCode(7);
    m_settings.setGeneratedKey(tmpCode);
    ui->line_code->setText(tmpCode);
}

void NewGame::onBack()
{
    reject();
}




