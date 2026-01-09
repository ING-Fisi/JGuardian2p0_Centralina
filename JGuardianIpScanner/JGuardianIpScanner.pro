TEMPLATE = app
CONFIG += console c++11
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        main.cpp

unix:!macx: LIBS += -L$$PWD/../LIB/EIPScanner/build/src/ -lEIPScanner

INCLUDEPATH += $$PWD/../LIB/EIPScanner/src
DEPENDPATH += $$PWD/../LIB/EIPScanner/src



# Default rules for deployment.
qnx: target.path = /home/fisitron/$${TARGET}/bin
else: unix:!android: target.path = /home/fisitron/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
