#include "GenICamAttribute.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    CGenICamAttribute w;
    w.show();

    return a.exec();
}
