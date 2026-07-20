#include <QCoreApplication>
#include "daemon.h"

using namespace std;

int main(int argc, char *argv[])
{
    QCoreApplication::setOrganizationName("harbour-rockbridged");
    QCoreApplication::setApplicationName("harbour-rockbridged");

    QCoreApplication app(argc, argv);

    // Initialize daemon after app to not have QSocketNotifier complain about QThread.
    Daemon daemon;

    return app.exec();
}
