QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

CONFIG(debug, debug|release) {
     SUBFILE = "debug"
}else{
     SUBFILE = "release"
}


win32 {
contains(QT_ARCH,i386){
    PLATFORM = "x86"
}else{
    PLATFORM = "x64"
}
    SYSTEM = "windows"
}

linux {
contains(QT_ARCH,arm64){
    PLATFORM = "arm64"
}else{
    PLATFORM = "x86"
}
    SYSTEM = "linux"

    QMAKE_LFLAGS += "-Wl,--no-as-needed,-ldl,-rpath,\'\$$ORIGIN\'"
}

DESTDIR = $$PWD/../bin/$$SYSTEM/$$PLATFORM/$$SUBFILE
UI_DIR = $$PWD/../out/$$TARGET/ui
MOC_DIR = $$PWD/../out/$$TARGET/moc
OBJECTS_DIR = $$PWD/../out/$$TARGET/obj
RCC_DIR = $$PWD/../out/$$TARGET/rcc

INCLUDEPATH += ../module \
               ../utils \
               ../sdk/inc

SOURCES += \
    ImageSaving.cpp \
    PanelDraw.cpp \
    PanelSave.cpp \
    main.cpp \
    ../module/HelperCamera.cpp \
    ../module/HelperDraw.cpp \
    ../module/HelperFps.cpp \
    ../module/HelperImageSave.cpp

HEADERS += \
    ImageSaving.h \
    ../module/HelperCamera.h \
    ../module/HelperDraw.h \
    ../module/HelperFps.h \
    ../module/HelperImageSave.h \
    ../sdk/inc/TUDefine.h \
    ../sdk/inc/TUCamApi.h \
    PanelDraw.h \
    PanelSave.h

FORMS += \
    ImageSaving.ui \
    PanelSave.ui \
    PanelDraw.ui

LIBS += -L$$PWD/../sdk/lib/x64 -lTUCam

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
