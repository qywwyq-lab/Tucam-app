#include "ColorAjustment.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    CColorAjustment w;
    w.show();

    return a.exec();
}
