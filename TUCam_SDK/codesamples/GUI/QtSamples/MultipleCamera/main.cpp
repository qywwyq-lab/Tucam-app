#include "MultipleCamera.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    CMultipleCamera w;
    w.show();

    return a.exec();
}
