TEMPLATE = app
CONFIG += console c++11
CONFIG -= app_bundle

QT += core dbus contacts network
QT -= gui

DBUS_INTERFACES += libwatchfish/org.nemomobile.voicecall.VoiceCall.xml libwatchfish/org.nemomobile.voicecall.VoiceCallManager.xml

DEFINES += MER_EDITION_SAILFISH

CONFIG += link_pkgconfig
PKGCONFIG += dbus-1

SOURCES += \
        daemon.cpp \
        socket.cpp \
        main.cpp \
        libwatchfish/notification.cpp \
        libwatchfish/notificationmonitor.cpp \
        libwatchfish/voicecallcontroller_sailfish.cpp \
        libwatchfish/voicecallcontrollerbase.cpp

HEADERS += \
        daemon.h \
        socket.h \
        libwatchfish/notification.h \
        libwatchfish/notificationmonitor.h \
        libwatchfish/notificationmonitor_p.h \
        libwatchfish/voicecallcontroller_sailfish.h \
        libwatchfish/voicecallcontroller.h \
        libwatchfish/voicecallcontroller_p.h \
        libwatchfish/voicecallcontrollerbase.h

TARGET = harbour-rockbridged

INSTALLS += target systemd

target.path = /usr/bin

systemd.files = $${TARGET}.service
systemd.path = /usr/lib/systemd/user
