TEMPLATE = app
QT += core gui widgets
CONFIG += c++17
QMAKE_CXXFLAGS += -Wall -pthread

SOURCES += source/communication.cpp source/data_online.cpp
SOURCES += source/functions.cpp source/main.cpp source/options.cpp
SOURCES += source/visual_component_indicator.cpp
SOURCES += source/visual_component_rotation.cpp
SOURCES += source/visual_components_lamps.cpp
SOURCES += source/window_start.cpp

HEADERS += source/communication.h source/data_online.h source/data_struct.h
HEADERS += source/functions.h source/options.h
HEADERS += source/visual_component_indicator.h
HEADERS += source/visual_component_rotation.h
HEADERS += source/visual_components_lamps.h
HEADERS += source/window_start.h

DESTDIR = ./output

TARGET = lesson_4

