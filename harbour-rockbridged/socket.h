#ifndef SOCKET_H
#define SOCKET_H

#include <QObject>
#include <QLocalServer>

class SocketServer : public QObject {
    Q_OBJECT
public:
    explicit SocketServer(QObject *parent = nullptr);

private:
    QLocalServer *server;
};

#endif // SOCKET_H
