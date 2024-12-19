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
    GameSett(const GameSett &other);
    ~GameSett();
    GameSett& operator=(const GameSett& other);

    int getSoundIntensity() const;
    bool isMusicOn() const;

private slots:
    void toggleMusic();

signals:
    void musicToggled(bool musicOn);
    void soundIntensityChanged(int intensity);

private:
    Ui::GameSett *ui;
    bool musicOn=true;
};

#endif // GAMESETTINGS_H
