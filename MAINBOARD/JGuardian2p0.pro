TEMPLATE = app
CONFIG += console c++11
CONFIG -= app_bundle
CONFIG -= qt
DEFINES += LINUX

CONFIG += c++17

//**************************************

DEFINES += CUNEO_2


///***********************************

SOURCES += \
    Analog.cpp \
    JGuardian.cpp \
    Logger.cpp \
    gpio.cpp

HEADERS += \
    Analog.h \
    CppTimer.h \
    JGuardian.h \
    Logger.h \
    command.h \
    gpio.h


# Default rules for deployment.
qnx: target.path = /home/fisitron/$${TARGET}/bin
else: unix:!android: target.path = /home/fisitron/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target


LIBS += -lssl
LIBS += -lcrypto
LIBS += -lgpiod
LIBS += -lcurl



win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../LIB/paho.mqtt.c/build/src/release/ -lpaho-mqtt3as
else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../LIB/paho.mqtt.c/build/src/debug/ -lpaho-mqtt3as
else:unix: LIBS += -L$$PWD/../LIB/paho.mqtt.c/build/src/ -lpaho-mqtt3as

INCLUDEPATH += $$PWD/../LIB/paho.mqtt.c/src
DEPENDPATH += $$PWD/../LIB/paho.mqtt.c/src

win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../LIB/jwt-cpp/build/src/release/ -ljwt
else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../LIB/jwt-cpp/build/src/debug/ -ljwt
else:unix: LIBS += -L$$PWD/../LIB/jwt-cpp/build/src/ -ljwt

INCLUDEPATH += $$PWD/../LIB/jwt-cpp/src/include
DEPENDPATH += $$PWD/../LIB/jwt-cpp/src/include

win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$PWD/../LIB/jwt-cpp/build/src/release/libjwt.a
else:win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$PWD/../LIB/jwt-cpp/build/src/debug/libjwt.a
else:win32:!win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$PWD/../LIB/jwt-cpp/build/src/release/jwt.lib
else:win32:!win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$PWD/../LIB/jwt-cpp/build/src/debug/jwt.lib
else:unix: PRE_TARGETDEPS += $$PWD/../LIB/jwt-cpp/build/src/libjwt.a

INCLUDEPATH += $$PWD/../LIB/tomlplusplus/include/
DEPENDPATH += $$PWD/../LIB/tomlplusplus/include/
