QT += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = PlotifyQt
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    welcomescreen.cpp \
    cityselectiondialog.cpp \
    buyflowdialog.cpp \
    sellflowdialog.cpp \
    plotdatamanager.cpp \
    plotlistingview.cpp \
    plotdetailsdialog.cpp \
    styles.cpp

HEADERS += \
    mainwindow.h \
    welcomescreen.h \
    cityselectiondialog.h \
    buyflowdialog.h \
    sellflowdialog.h \
    plotdatamanager.h \
    plotlistingview.h \
    plotdetailsdialog.h \
    styles.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
