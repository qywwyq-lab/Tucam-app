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

include(3rdParty/qtpropertybrowser/qtpropertybrowser.pri)
include(3rdParty/globalsubject/GlobalSubject.pri)

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    manager/camerainterfacemanager.cpp \
    manager/cameramanager.cpp \
    manager/fpscalculatemanager.cpp \
    manager/framecountcalculatemanager.cpp \
    manager/framemanager.cpp \
    manager/gigecameramanager.cpp \
    manager/genicammanager.cpp \
    manager/imageinfomanager.cpp \
    manager/previewmanager.cpp \
    manager/usbcameramanager.cpp \
    preview/cameradrawframe.cpp \
    preview/cameradrawview.cpp \
    ui/cameraproperty.cpp \
    ui/commonproperty.cpp \
    ui/genicaminteface.cpp \
    ui/imageadjustment.cpp \
    ui/imagecapture.cpp \
    ui/imageinfowidget.cpp \
    ui/videoconfigdialog.cpp \
    ui/imagecoloradjustment.cpp \
    module/DecoderBayer.cpp \
    module/DecoderCallbackRaw.cpp \


HEADERS += \
    mainwindow.h \
    manager/camerainterfacemanager.h \
    manager/cameramanager.h \
    manager/fpscalculatemanager.h \
    manager/framecountcalculatemanager.h \
    manager/framemanager.h \
    manager/gigecameramanager.h \
    manager/genicammanager.h \
    manager/imageinfomanager.h \
    manager/previewmanager.h \
    manager/usbcameramanager.h \
    preview/cameradrawframe.h \
    preview/cameradrawview.h \
    ui/cameraproperty.h \
    ui/commonproperty.h \
    ui/genicaminteface.h \
    ui/imageadjustment.h \
    ui/imagecapture.h \
    ui/imageinfowidget.h \
    ui/videoconfigdialog.h \
    ui/imagecoloradjustment.h \
    module/DecoderBayer.h \
    module/DecoderCallbackRaw.h \


FORMS += \
    mainwindow.ui \
    ui/cameraproperty.ui \
    ui/commonproperty.ui \
    ui/genicaminteface.ui \
    ui/imageadjustment.ui \
    ui/imagecapture.ui \
    ui/imageinfowidget.ui \
    ui/videoconfigdialog.ui \
    ui/imagecoloradjustment.ui

SAMPLEPRO_LIBDIR = $$PWD/3rdParty
SAMPLEPRO_INCDIR = $$PWD/3rdParty

INCLUDEPATH +=  $$SAMPLEPRO_INCDIR/sdk/inc \
                $$SAMPLEPRO_INCDIR/other/inc
win32 {
    INCLUDEPATH += $$SAMPLEPRO_INCDIR/multifile/Windows/inc
} else:unix:!macx {
    INCLUDEPATH += $$SAMPLEPRO_INCDIR/multifile/Linux/inc
}

INCLUDEPATH +=  $$PWD/manager \
                $$PWD/preview \
                $$PWD/module \
                $$PWD/ui

win32 {
    LIBS += -L$$SAMPLEPRO_LIBDIR/multifile/Windows/lib/x64 -lMultiFile
    LIBS += -L$$SAMPLEPRO_LIBDIR/sdk/lib/x64 -lTUCam
} else:unix:!macx {
    contains( QT_ARCH, x86_64) {
        LIBS += -L$$SAMPLEPRO_LIBDIR/multifile/Linux/lib/linux64 -lMultiFile
        LIBS += -L$$SAMPLEPRO_LIBDIR/sdk/lib/linux64 -lTUCam
    }

    contains( QT_ARCH, arm64) {
        LIBS += -L$$SAMPLEPRO_LIBDIR/multifile/Linux/lib/arm64 -lMultiFile
        LIBS += -L$$SAMPLEPRO_LIBDIR/sdk/lib/arm64 -lTUCam
    }
}

DEFINES += CAMERAMAINMANAGER_LIBRARY

CONFIG(debug, debug|release) {
    DESTDIR = $$PWD/../bin
} else {
    DESTDIR = $$PWD/../bin
}

RC_FILE += \
    version.rc

DISTFILES += \
    version.rc

RESOURCES += \
    samplepro.qrc
