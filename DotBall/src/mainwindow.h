#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>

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
    void openHelpWindow();
    void openNewGameWindow();
    void backToMainMenu();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
