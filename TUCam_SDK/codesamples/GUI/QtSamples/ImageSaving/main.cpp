#include "ImageSaving.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    CImageSaving w;
    w.show();
    return a.exec();
}
