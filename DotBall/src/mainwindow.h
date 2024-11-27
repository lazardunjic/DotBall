#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
protected:
    void paintEvent(QPaintEvent *event) override; // Deklaracija paintEvent funkcije
private slots:
    void openGameSettings();
    void openJoinGame();
    void openBestPlayers();

private slots:
    void openHelpWindow();
    void openNewGameWindow();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
