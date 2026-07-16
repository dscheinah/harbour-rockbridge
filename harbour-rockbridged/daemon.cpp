#include "daemon.h"
#include <QProcess>

Daemon::Daemon()
{
    connect(&notificationMonitor, &watchfish::NotificationMonitor::notification, this, &Daemon::notification);
    connect(&voiceCallController, &watchfish::VoiceCallController::ringingChanged, this, &Daemon::call);
}

void Daemon::notification(watchfish::Notification *notification)
{
    QStringList arguments;

    arguments << "am" << "broadcast";

    arguments << "-a" << "nodomain.freeyourgadget.gadgetbridge.command.DEBUG_SEND_NOTIFICATION";
    arguments << "-e" << "sender" << notification->appName();
    arguments << "-e" << "subject" << notification->summary();
    arguments << "-e" << "body" << notification->body();
    arguments << "-e" << "phoneNumber" << " ";

    arguments << "nodomain.freeyourgadget.gadgetbridge";

    qDebug() << arguments;
    QProcess().startDetached("appsupport-attach", arguments);
}

void Daemon::call()
{
    QStringList arguments;

    arguments << "am" << "broadcast";

    if (voiceCallController.ringing()) {
        arguments << "-a" << "nodomain.freeyourgadget.gadgetbridge.command.DEBUG_INCOMING_CALL";
        arguments << "-e" << "caller" << voiceCallController.findPersonByNumber(voiceCallController.callerId());
    } else {
        arguments << "-a" << "nodomain.freeyourgadget.gadgetbridge.command.DEBUG_END_CALL";
    }

    arguments << "nodomain.freeyourgadget.gadgetbridge";

    qDebug() << arguments;
    QProcess().startDetached("appsupport-attach", arguments);
}
