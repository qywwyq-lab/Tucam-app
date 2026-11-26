#include "GPSSetting.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    CGPSSetting w;
    w.show();
    return a.exec();
}
