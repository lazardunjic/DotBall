#include "newGame.h"

#include "ui_newGame.h"

#include <QRandomGenerator>

NewGame::NewGame(QWidget *parent) : QDialog(parent), ui(new Ui::NewGame) {
    ui->setupUi(this);

    ui->spinBox_time->setEnabled(false);
    ui->spinBox_goals->setEnabled(false);
    ui->line_code->setEnabled(false);

    connect(ui->pushButton_back, &QPushButton::clicked, this, &NewGame::onHostGame);
    connect(ui->pushButton_createCode, &QPushButton::clicked, this, &NewGame :: onCreateCode);
    connect(ui->pushButton_back, &QPushButton::clicked, this, &NewGame :: onBack);

    connect(ui->button_1v1, &QRadioButton::toggled, this, &NewGame::onNumPlayerChanged);
    connect(ui->button_2v2, &QRadioButton::toggled, this, &NewGame::onNumPlayerChanged);


    connect(ui->button_timer,&QRadioButton :: toggled,this,&NewGame :: onModeChanged);
    connect(ui->button_goals,&QRadioButton :: toggled,this,&NewGame :: onModeChanged);

    //boja
    connect(ui->radioButton_colorBlue,&QRadioButton :: toggled, this, &NewGame :: onColorChanged);
    connect(ui->radioButton_colorRed,&QRadioButton :: toggled, this, &NewGame :: onColorChanged);
}



NewGame::~NewGame() {
    delete ui;  // Oslobađa memoriju
}

QString NewGame::generateRandomCode(int len)
{
    const QString possibleChars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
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
        m_settings.setMode("Goal Limit");
    }else if(ui->button_timer->isChecked()){
        m_settings.setMode("Timer");
    }

    // color
    if(ui->radioButton_colorRed->isChecked()){
        m_settings.setTeamColor("Red");
    }else if(ui->radioButton_colorBlue->isChecked()){
        m_settings.setTeamColor("Blue");
    }

    //TODO validacija unetih podataka

    accept();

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

void NewGame::onModeChanged(bool checked)
{

}

void NewGame::onNumPlayerChanged(bool checked)
{

}

void NewGame::onColorChanged(bool checked)
{

}


