#ifndef NEWGAME_H
#define NEWGAME_H

#include "newGameSettings.h"
#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui {
class NewGame;
}
QT_END_NAMESPACE

class NewGame : public QDialog {
    Q_OBJECT

public:
    explicit NewGame(QWidget *parent = nullptr);
    ~NewGame();
    QString generateRandomCode(int len);

private slots:
    void onHostGame();
    void onCreateCode();
    void onBack();
    void onModeChanged(bool checked);
    void onNumPlayerChanged(bool checked);
    void onColorChanged(bool checked);


private:
    Ui::NewGame *ui;
    NewGameSettings m_settings;


};

#endif // NEWGAME_H
