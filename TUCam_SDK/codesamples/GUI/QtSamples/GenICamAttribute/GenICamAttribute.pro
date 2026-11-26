#-------------------------------------------------
#
# Project created by QtCreator 2024-08-27T17:15:29
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = GenICamAttribute
TEMPLATE = app
include(src/qtpropertybrowser.pri)

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

CONFIG += _AMD64_

# You can also make your code fail to compile if you use deprecated APIs.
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
        main.cpp \
        PanelControl.cpp \
        PanelDraw.cpp \
        ../module/HelperCamera.cpp \
        ../module/HelperDraw.cpp \
        ../module/HelperFps.cpp \
        ../module/HelperImageSave.cpp \
        ../module/HelperQueue.cpp \
        ../module/HelperStreamSave.cpp \
        ../module/HelperRam.cpp \
        ../utils/DataBlockPool.cpp \
        ../utils/DataBlockRing.cpp \
    PanelAttributeDevice.cpp \
    PanelAttributeStream.cpp \
    GenICamAttribute.cpp \
    TUStringFactory.cpp \
    TUStringPropertyManager.cpp

HEADERS += \
        PanelControl.h \
        PanelDraw.h \
        ../module/HelperCamera.h \
        ../module/HelperDraw.h \
        ../module/HelperFps.h \
        ../module/HelperImageSave.h \
        ../module/HelperQueue.h \
        ../module/HelperStreamSave.h \
        ../module/HelperRam.h \
        ../utils/DataBlockPool.h \
        ../utils/DataBlockRing.h \
        ../sdk/inc/TUDefine.h \
        ../sdk/inc/TUCamApi.h \
        ../sdk/inc/MultiFile.h \
    PanelAttributeDevice.h \
    PanelAttributeStream.h \
    tucommondef.h \
    GenICamAttribute.h \
    TUStringFactory.h \
    TUStringPropertyManager.h

FORMS += \
        PanelControl.ui \
        PanelDraw.ui \
    GenICamAttribute.ui

LIBS += -L$$PWD/../sdk/lib/x64 -lTUCam -lMultiFile



