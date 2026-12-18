#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QCoreApplication::setApplicationName("TaskManager");
    MainWindow w;
    w.show();
    return a.exec();
}
