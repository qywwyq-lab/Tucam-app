#include "ImageProcessingAdjustment.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    CImageProcessingAdjustment w;
    w.show();

    return a.exec();
}
