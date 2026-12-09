#include "socket.h"
#include <QLocalServer>
#include <QLocalSocket>
#include <QStandardPaths>
#include <QDebug>

class SocketServer : public QObject {
    Q_OBJECT
public:
    SocketServer(QObject *parent = nullptr) : QObject(parent) {
        QString socketPath = QDir::homePath() + "/android_storage/harbour-rockbridge.socket";

        server = new QLocalServer(this);

        connect(server, &QLocalServer::newConnection, this, [this](){
            QLocalSocket *socket = server->nextPendingConnection();
            connect(socket, &QLocalSocket::readyRead, this, [this, socket](){
                qDebug() << "Received:" << socket->readAll();
            });
        });

        server->listen(socketPath);
    }

private:
    QLocalServer *server;
};
