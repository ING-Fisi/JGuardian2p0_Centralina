TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

DEFINES += CPPHTTPLIB_OPENSSL_SUPPORT

SOURCES += \
        main.cpp


LIBS += -lssl
LIBS += -lcrypto
#LIBS += -lcurl

INCLUDEPATH += $$PWD/../LIB/cpp-httplib
DEPENDPATH += $$PWD/../LIB/cpp-httplib
