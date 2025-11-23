#include "mainwindow.hh"


#include <QApplication>



int main(int argc, char *argv[])
{
    qRegisterMetaType<QPair<int, int>>();
    QApplication a(argc, argv);
    MainWindow w;
    w.show();

    return a.exec();
}
