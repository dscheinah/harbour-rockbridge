#include <QCoreApplication>
#include "daemon.h"
#include <unistd.h>

using namespace std;

int main(int argc, char *argv[])
{
    if (setuid(0) < 0) {
        return 1;
    }

    QCoreApplication::setSetuidAllowed(true);

    QCoreApplication::setOrganizationName("harbour-rockbridged");
    QCoreApplication::setApplicationName("harbour-rockbridged");

    Daemon daemon;

    QCoreApplication app(argc, argv);
    return app.exec();
}
