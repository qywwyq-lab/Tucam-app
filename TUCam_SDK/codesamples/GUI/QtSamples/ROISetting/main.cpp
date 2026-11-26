#include "ROISetting.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    CROISetting w;
    w.show();

    return a.exec();
}
