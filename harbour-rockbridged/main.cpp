#include <QCoreApplication>
#include "daemon.h"
#include <unistd.h>

using namespace std;

int main(int argc, char *argv[])
{
    QCoreApplication::setSetuidAllowed(true);

    QCoreApplication::setOrganizationName("harbour-rockbridged");
    QCoreApplication::setApplicationName("harbour-rockbridged");

    Daemon daemon;
    // MUST run after daemon initialization to not lock the contacts database by root.
    // But we need root for the daemon to be able to run appsupport-attach.
    if (setuid(0) < 0) {
        return 1;
    }

    QCoreApplication app(argc, argv);
    return app.exec();
}
