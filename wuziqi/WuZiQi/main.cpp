#include "mainwindow.h"
#include <QApplication>


//mvc  数据层  用什么表示五子棋
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();

    return a.exec();
}
