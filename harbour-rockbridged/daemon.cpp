#include "daemon.h"
#include <QProcess>

void sendIntentToAllSupportedPackages(QStringList arguments)
{
    qDebug() << arguments;

    QStringList mainline = arguments;
    QStringList banglejs = arguments;

    mainline << "nodomain.freeyourgadget.gadgetbridge";
    banglejs << "com.espruino.gadgetbridge.banglejs ";

    QProcess::startDetached("harbour-rockbridge-attach", mainline);
    QProcess::startDetached("harbour-rockbridge-attach", banglejs);
}

Daemon::Daemon()
{
    connect(&notificationMonitor, &watchfish::NotificationMonitor::notification, this, &Daemon::notification);
    connect(&voiceCallController, &watchfish::VoiceCallController::ringingChanged, this, &Daemon::call);
}

void Daemon::notification(watchfish::Notification *notification)
{
    // Filters things like the generic "E-Mail" notification that is send in addition to the real mail.
    if (notification->summary() == "" && notification->body() == "") {
        return;
    }

    QStringList arguments;

    arguments << "am" << "broadcast";

    arguments << "-a" << "nodomain.freeyourgadget.gadgetbridge.command.DEBUG_SEND_NOTIFICATION";
    arguments << "-e" << "sender" << notification->appName();
    arguments << "-e" << "subject" << notification->summary();
    arguments << "-e" << "body" << notification->body();
    // There is no phoneNumber, but prevent Gadgetbridge to fill in a debug default.
    arguments << "-e" << "phoneNumber" << "";

    sendIntentToAllSupportedPackages(arguments);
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

    sendIntentToAllSupportedPackages(arguments);
}
