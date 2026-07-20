TEMPLATE = app
CONFIG += console
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        main.c

TARGET = harbour-rockbridge-attach

INSTALLS += target

target.path = /usr/bin
