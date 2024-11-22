#include "gameSettings.h"
#include "ui_gameSettings.h"

GameSett::GameSett(QWidget *parent)
    : QDialog(parent), ui(new Ui::GameSett), musicOn(true) {
      ui->setupUi(this);

    // Povezivanje dugmeta sa funkcijom za uključivanje/isključivanje muzike
    connect(ui->toggleMusicButton, &QPushButton::clicked, this, &GameSett::toggleMusic);
}


GameSett::~GameSett() {
    delete ui;
}

int GameSett::getSoundIntensity() const {
    return ui->soundSlider->value(); // Vraća vrednost klizača
}

bool GameSett::isMusicOn() const {
    return musicOn; // Vraća status muzike
}

void GameSett::toggleMusic() {
    musicOn = !musicOn; // Menja status muzike
    ui->toggleMusicButton->setText(musicOn ? "Music: On" : "Music: Off");
}
