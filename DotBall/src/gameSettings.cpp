#include "gameSettings.h"
#include "ui_gameSettings.h"
#include <QMediaPlayer>

GameSett::GameSett(QWidget *parent)
    : QDialog(parent), ui(new Ui::GameSett), musicOn(true) {
      ui->setupUi(this);
    ui->soundSlider->setValue(30);
    // Povezivanje dugmeta sa funkcijom za uključivanje/isključivanje muzike
    connect(ui->toggleMusicButton, &QPushButton::clicked, this, &GameSett::toggleMusic);
    connect(ui->soundSlider, &QSlider::valueChanged, this, &GameSett::soundIntensityChanged);

}


GameSett::~GameSett() {
    delete ui;
}

int GameSett::getSoundIntensity() const {
    return ui->soundSlider->value(); // Vraća vrednost klizača
}

bool GameSett::isMusicOn() const {
    return ui->toggleMusicButton->isChecked();
}
void GameSett::toggleMusic() {
    musicOn = !musicOn; // Menja status muzike
    ui->toggleMusicButton->setText(musicOn ? "Music: On" : "Music: Off");
    emit musicToggled(musicOn); // Emituje signal sa novim stanjem
}

