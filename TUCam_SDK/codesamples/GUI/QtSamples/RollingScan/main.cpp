#include "RollingScan.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    CRollingScan w;
    w.show();
    return a.exec();
}
