//#include "mainwindow.h"
#include "game.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
<<<<<<< .merge_file_UgytAK
    // a.setStyleSheet("QPushButton:focus { outline: none; }");
    // MainWindow w;
    // w.show();

    // samo trenutno je ovako
    Game* game = new Game();
    game->show();

=======
    a.setStyleSheet("QPushButton:focus { outline: none; }");
    MainWindow w;
    w.show();
>>>>>>> .merge_file_K0dDNw

    return a.exec();
}
