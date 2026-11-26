#-------------------------------------------------
#
# Project created by QtCreator 2019-06-17T15:46:12
#
#-------------------------------------------------
greaterThan(QT_MAJOR_VERSION, 4): QT *= widgets
INCLUDEPATH += $$PWD
DEPENDPATH += $$PWD

SOURCES += $$PWD/globalsubject.cpp \
    $$PWD/globalsubjectapi.cpp

HEADERS += $$PWD/globalsubject.h\
    $$PWD/globalsubjectapi.h

unix {
    target.path = /usr/lib
    INSTALLS += target
}

win32 {

}
