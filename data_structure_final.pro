QT += widgets

CONFIG += c++17

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    metronetwork.cpp \
    metromapwidget.cpp \
    routepanel.cpp \
    shanghaidata.cpp \
    addlinedialog.cpp \
    theme.cpp

HEADERS += \
    mainwindow.h \
    station.h \
    metroline.h \
    metronetwork.h \
    metromapwidget.h \
    routepanel.h \
    shanghaidata.h \
    addlinedialog.h \
    theme.h

FORMS += \
    mainwindow.ui

TRANSLATIONS += \
    data_structure_final_zh_CN.ts
CONFIG += lrelease
CONFIG += embed_translations

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
