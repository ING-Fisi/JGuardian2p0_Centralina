TEMPLATE = app
CONFIG += console c++11
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        Analog.cpp \
        main.cpp


# Default rules for deployment.
qnx: target.path = /home/fisitron/$${TARGET}/bin
else: unix:!android: target.path = /home/fisitron/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

HEADERS += \
    Analog.h \
    CppTimerCallbackInterface.h
