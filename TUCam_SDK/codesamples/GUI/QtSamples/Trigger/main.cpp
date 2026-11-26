#include "Trigger.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    CTrigger w;
    w.show();

    return a.exec();
}
