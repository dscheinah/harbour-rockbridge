#include <QCoreApplication>
#include "daemon.h"
#include "socket.h"

using namespace std;

int main(int argc, char *argv[])
{
    QCoreApplication::setOrganizationName("harbour-rockbridged");
    QCoreApplication::setApplicationName("harbour-rockbridged");

    QCoreApplication app(argc, argv);

    // Initialize daemon after app to not have QSocketNotifier complain about QThread.
    Daemon daemon;

    // Create socket server for triggered action communication.
    new SocketServer(&app);

    return app.exec();
}
