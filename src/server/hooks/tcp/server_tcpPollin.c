/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Server tcp pollin hook
*/
#include <asm-generic/errno-base.h>
#include <errno.h>
#include <stddef.h>
#include <sys/epoll.h>
#include "gnet/macros/errdef.h"
#include "../../server.h"
#include "../../../connection/connection.h"
#include "../../pool/pool.h"
#include "gnet/utils/monotonic.h"

static int __gnServer_accept(
    gnServer *server
)
{
    gnConnection *newConn = NULL;

    if (!server)
        return KNEVTARGS;
    newConn = gnConnection_accept(server);
    if (!newConn)
        return KNEVTERR;
    gnInfo(server->logger, "Connection [%d] from %s:%d", newConn->fd, newConn->ip, newConn->port);
    if (gnPool_registerFd(&server->pool, newConn->fd, newConn, EPOLLIN) != KNEVTOK) {
            gnError(server->logger, "Connection [%d]: failed to add to pool", newConn->fd);
            gnConnection_destroy(newConn);
            return KNEVTERR;
    }
    gnInfo(server->logger, "Connection [%d]: added to pool", newConn->fd);
    if (server->onConnection) {
        switch (server->onConnection(server, newConn)) {
            case KNEVTOK:
                break;
            default:
                gnError(server->logger, "Connection [%d]: Error on \"onConnection\" callback", newConn->fd);
                gnServer_kick(server, newConn);
                return KNEVTKICK;
        }
    }
    return KNEVTOK;
}

static int __gnServer_receiveData(
    gnServer *server,
    gnConnection *conn
)
{
    uint8_t kronkbuffer[KNBUFFSIZ] = {0};

    if (!server || !conn) {
        return KNEVTARGS;
    }
    ssize_t reads = recv(conn->fd, kronkbuffer, sizeof(kronkbuffer), 0);
    if (reads > 0) {
        gnInfo(server->logger, "Connection [%d] sends %zd bytes", conn->id, reads);
        conn->last_data = monotonic();
        if (server->onRead) {
            server->onRead(conn, kronkbuffer, reads);
        }
    } else if (reads == 0) {
        gnError(server->logger, "Connection [%d]: connection lost", conn->id);
        return KNEVTKICK;
    } else {
        if (errno != EAGAIN && errno != EWOULDBLOCK) {
            gnError(server->logger, "Connection [%d]: connection lost", conn->id);
            return KNEVTKICK;
        }
    }
    return KNEVTOK;
}


int gnServer_tcpPollinHook(
    gnServer* server,
    gnConnection *conn
)
{
    if (!conn) {
        gnInfo(server->logger, "New connection request received");
        if (__gnServer_accept(server) != KNEVTOK) {
            gnError(server->logger, "Connection request declined");
        }
    } else {
        gnInfo(server->logger, "Data received");
        switch (__gnServer_receiveData(server, conn)) {
            case KNEVTERR:
                gnError(server->logger, "Connection [%d]: Error while receiving data", conn->id);
                break;
            case KNEVTKICK:
                gnServer_kick(server, conn);
                return KNEVTKICK;
            default:
                break;
        }
    }
    return KNEVTOK;
}
