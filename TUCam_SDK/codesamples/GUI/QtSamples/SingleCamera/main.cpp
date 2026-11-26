#include "SingleCamera.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    CSingleCamera w;
    w.show();

    return a.exec();
}
