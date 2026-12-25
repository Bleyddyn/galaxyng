CONFIG -= qt

TEMPLATE = lib
# TODO Figure out how to make both static and dynamic libraries
#CONFIG += staticlib
CONFIG += static_and_shared
DEFINES += GALAXYNG_LIBRARY

CONFIG += c++23
QMAKE_CXXFLAGS += -std=c++23

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Alliance.cpp \
    Battle.cpp \
    Bombing.cpp \
    FleetName.cpp \
    Game.cpp \
    GameOpt.cpp \
    GameSpecification.cpp \
    Group.cpp \
    Participant.cpp \
    Planet.cpp \
    PlanetClaim.cpp \
    Player.cpp \
    ShipType.cpp

HEADERS += \
    Alliance.h \
    Battle.h \
    Bombing.h \
    FleetName.h \
    Game.h \
    GameOpt.h \
    GameSpecification.h \
    Group.h \
    Participant.h \
    Planet.h \
    PlanetClaim.h \
    Player.h \
    ShipType.h

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target

DISTFILES +=
