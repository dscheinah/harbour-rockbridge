#include <QCoreApplication>
#include "daemon.h"

using namespace std;

int main(int argc, char *argv[])
{
    QCoreApplication::setOrganizationName("harbour-rockbridged");
    QCoreApplication::setApplicationName("harbour-rockbridged");

    Daemon daemon;

    QCoreApplication app(argc, argv);
    return app.exec();
}
