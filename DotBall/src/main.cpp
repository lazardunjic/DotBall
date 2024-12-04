//#include "mainwindow.h"
#include "game.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // a.setStyleSheet("QPushButton:focus { outline: none; }");
    // MainWindow w;
    // w.show();

    // samo trenutno je ovako
    Game* game = new Game();
    game->show();


    return a.exec();
}
