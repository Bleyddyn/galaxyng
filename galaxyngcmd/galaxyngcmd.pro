TEMPLATE = app
CONFIG += console c++23
CONFIG -= app_bundle
CONFIG -= qt

CONFIG += c++23
QMAKE_CXXFLAGS += -std=c++23

SOURCES += \
        main.cpp

HEADERS += \

INCLUDEPATH = "../galaxynglib"
LIBS += -L../galaxynglib -lgalaxynglib
# LIBS += -L/usr/lib/x86_64-linux-gnu -lboost_program_options
LIBS += -lboost_program_options

