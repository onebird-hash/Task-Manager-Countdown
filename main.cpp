#include "mainwidget.h"
#include "mymenu.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWidget w;
    w.show();
//    MainWindow w1;
//    w1.show();
    return a.exec();
}
