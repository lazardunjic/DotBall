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
    QString getUsername() const;
    QString getGameCode() const;
protected:
    void paintEvent(QPaintEvent *event) override; // Deklaracija paintEvent funkcije
private slots:
    void openGameSettings();
    void openJoinGame();
    void openBestPlayers();
    void openHelpWindow();
    void openNewGameWindow();
    void backToMainMenu();
    //createpage
    void on_pushButton_back_clicked();
    //joinpage
    void on_pushButton_join_clicked();
    void on_pushButton_back2_clicked();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
