#ifndef NEWGAME_H
#define NEWGAME_H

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

private slots:
    void toggleSpinBoxT(bool isChecked);
    void toggleSpinBoxG(bool isChecked);


private:
    Ui::NewGame *ui;
};

#endif // NEWGAME_H
