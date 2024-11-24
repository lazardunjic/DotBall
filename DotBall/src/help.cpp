#include "help.h"

#include "ui_help.h"

Help::Help(QWidget *parent) : QDialog(parent), ui(new Ui::Help) {

    ui->setupUi(this);  // Povezuje UI sa GUI komponentama iz help.ui


}

Help::~Help() {
    delete ui;  // Oslobađa memoriju
}


