#ifndef GAMESETTINGS_H
#define GAMESETTINGS_H
#include <QDialog>

namespace Ui{
class GameSett;
}
class GameSett : public QDialog
{
    Q_OBJECT

public:
    GameSett(QWidget *parent = nullptr);
    ~GameSett();

    int getSoundIntensity() const;
    bool isMusicOn() const;

private slots:
    void toggleMusic();

private:
    Ui::GameSett *ui;
    bool musicOn;

};

#endif // GAMESETTINGS_H
