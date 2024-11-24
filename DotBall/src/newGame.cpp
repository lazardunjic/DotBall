#include "newGame.h"

#include "ui_newGame.h"

NewGame::NewGame(QWidget *parent) : QDialog(parent), ui(new Ui::NewGame) {
    ui->setupUi(this);

    ui->spinBox_time->setEnabled(false);
    ui->spinBox_goals->setEnabled(false);
    ui->line_code->setEnabled(false);

    connect(ui->button_timer,&QRadioButton :: toggled,this,&NewGame :: toggleSpinBoxT);
    connect(ui->button_goals,&QRadioButton :: toggled,this,&NewGame :: toggleSpinBoxG);

}

void NewGame :: toggleSpinBoxT(bool isChecked){
    ui->spinBox_time->setEnabled(isChecked);
}

void NewGame :: toggleSpinBoxG(bool isChecked){
    ui->spinBox_goals->setEnabled(isChecked);
}

NewGame::~NewGame() {
    delete ui;  // Oslobađa memoriju
}
