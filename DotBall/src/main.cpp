//#include "mainwindow.h"
#include "game.h"
#include <QApplication>
#include <QGraphicsView>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // a.setStyleSheet("QPushButton:focus { outline: none; }");
    // MainWindow w;
    // w.show();

    // samo trenutno je ovako
    Game* game = new Game();

    QGraphicsView* view1 = new QGraphicsView();
    view1->setScene(game->field());
    view1->setRenderHint(QPainter::Antialiasing);

    view1->setFixedSize(1260, 730);
    view1->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view1->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view1->show();


    // QGraphicsView* view2 = new QGraphicsView();
    // view2->setScene(game->field());
    // view2->setRenderHint(QPainter::Antialiasing);

    // view2->setFixedSize(1260, 730);
    // view2->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // view2->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // view2->show();


    return a.exec();
}
