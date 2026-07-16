#ifndef DAEMON_H
#define DAEMON_H

#include <QObject>
#include "libwatchfish/notification.h"
#include "libwatchfish/notificationmonitor.h"
#include "libwatchfish/voicecallcontroller.h"

class Daemon : public QObject
{
public:
    Daemon();
private:
    watchfish::NotificationMonitor notificationMonitor;
    watchfish::VoiceCallController voiceCallController;

    Q_SLOT void notification(watchfish::Notification *notification);
    Q_SLOT void call();
};

#endif // DAEMON_H
