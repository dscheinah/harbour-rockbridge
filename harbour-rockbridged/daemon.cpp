#include "daemon.h"
#include <QProcess>

void sendIntentToAllSupportedPackages(QString command, QStringList arguments)
{
    qDebug() << arguments;

    QStringList mainline = arguments;
    QStringList banglejs = arguments;

    mainline << "-a" << "nodomain.freeyourgadget.gadgetbridge.command." + command;
    banglejs << "-a" << "com.espruino.gadgetbridge.banglejs.command." + command;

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

    arguments << "-e" << "sender" << notification->appName();
    arguments << "-e" << "subject" << notification->summary();
    arguments << "-e" << "body" << notification->body();
    // There is no phoneNumber, but prevent Gadgetbridge to fill in a debug default.
    arguments << "-e" << "phoneNumber" << "";

    sendIntentToAllSupportedPackages("DEBUG_SEND_NOTIFICATION", arguments);
}

void Daemon::call()
{
    QStringList arguments;

    arguments << "am" << "broadcast";

    if (voiceCallController.ringing()) {
        QString caller = voiceCallController.findPersonByNumber(voiceCallController.callerId());
        if (caller.isEmpty()) {
            caller = "n/a";
        }
        arguments << "-e" << "caller" << caller;
        sendIntentToAllSupportedPackages("DEBUG_INCOMING_CALL", arguments);
    } else {
        sendIntentToAllSupportedPackages("DEBUG_END_CALL", arguments);
    }
}
