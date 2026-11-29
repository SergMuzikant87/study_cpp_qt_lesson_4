TEMPLATE = app
QT += core gui widgets
CONFIG += c++17
QMAKE_CXXFLAGS += -Wall -pthread

SOURCES += source/communication.cpp source/data_online.cpp\
source/functions.cpp source/main.cpp source/options.cpp\
source/visual_component_indicator.cpp\
source/visual_component_rotation.cpp\
source/visual_components_lamps.cpp\
source/window_start.cpp

HEADERS += source/communication.h source/data_online.h source/data_struct.h\
source/functions.h source/options.h\
source/visual_component_indicator.h\
source/visual_component_rotation.h\
source/visual_components_lamps.h\
source/window_start.h

DESTDIR = output
TARGET = lesson_4
