#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setStyleSheet("QPushButton:focus { outline: none; }");
    MainWindow w;
    w.show();


    return a.exec();
}
