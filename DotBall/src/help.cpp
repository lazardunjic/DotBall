#include "help.h"
#include "ui_help.h"
#include <QPainter>
#include <QPixmap>

Help::Help(QWidget *parent) : QDialog(parent), ui(new Ui::Help) {
    ui->setupUi(this);  // Inicijalizuje GUI komponente
}

Help::~Help() {
    delete ui;
}

void Help::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    QPixmap background(":/images/help.png");
    painter.drawPixmap(this->rect(), background.scaled(this->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
}
