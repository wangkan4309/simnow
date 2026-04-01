#-------------------------------------------------
#
# Project created by QtCreator 2022-08-16T19:06:11
#
#-------------------------------------------------

QT       += core gui printsupport

QT       += network

QT       += sql

UI_DIR=./

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = Myctp
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

CONFIG += c++11

SOURCES += \
        main.cpp \
        mainwindow.cpp \
        mdspi.cpp \
        qcustomplot.cpp \
        tradespi.cpp

HEADERS += \
        mainwindow.h \
        mdspi.h \
        qcustomplot.h \
        tradespi.h

FORMS += \
        mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target




win32:CONFIG(release, debug|release): LIBS += -L$$PWD/20210406_tradeapi64_se_windows/ -lthosttraderapi_se
else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/20210406_tradeapi64_se_windows/ -lthosttraderapi_se
else:unix: LIBS += -L$$PWD/20210406_tradeapi64_se_windows/ -lthosttraderapi_se

INCLUDEPATH += $$PWD/20210406_tradeapi64_se_windows
DEPENDPATH += $$PWD/20210406_tradeapi64_se_windows

win32:CONFIG(release, debug|release): LIBS += -L$$PWD/20210406_tradeapi64_se_windows/ -lthostmduserapi_se
else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/20210406_tradeapi64_se_windows/ -lthostmduserapi_se
else:unix: LIBS += -L$$PWD/20210406_tradeapi64_se_windows/ -lthostmduserapi_se

INCLUDEPATH += $$PWD/20210406_tradeapi64_se_windows
DEPENDPATH += $$PWD/20210406_tradeapi64_se_windows
