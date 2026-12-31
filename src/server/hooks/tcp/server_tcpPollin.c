/*
** FREE PROJECT, 2026
** GNET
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
        return GNEVTARGS;
    newConn = gnConnection_accept(server);
    if (!newConn)
        return GNEVTERR;
    gnInfo(server->logger, "Connection [%d] from %s:%d", newConn->fd, newConn->ip, newConn->port);
    if (gnPool_registerFd(&server->pool, newConn->fd, newConn, EPOLLIN) != GNEVTOK) {
            gnError(server->logger, "Connection [%d]: failed to add to pool", newConn->fd);
            gnConnection_destroy(newConn);
            return GNEVTERR;
    }
    gnInfo(server->logger, "Connection [%d]: added to pool", newConn->fd);
    if (server->onConnection) {
        switch (server->onConnection(server, newConn)) {
            case GNEVTOK:
                break;
            default:
                gnError(server->logger, "Connection [%d]: Error on \"onConnection\" callback", newConn->fd);
                gnServer_kick(server, newConn);
                return GNEVTKICK;
        }
    }
    return GNEVTOK;
}

static int __gnServer_receiveData(
    gnServer *server,
    gnConnection *conn
)
{
    uint8_t kronkbuffer[GNBUFFSIZ] = {0};

    if (!server || !conn) {
        return GNEVTARGS;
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
        return GNEVTKICK;
    } else {
        if (errno != EAGAIN && errno != EWOULDBLOCK) {
            gnError(server->logger, "Connection [%d]: connection lost", conn->id);
            return GNEVTKICK;
        }
    }
    return GNEVTOK;
}


int gnServer_tcpPollinHook(
    gnServer* server,
    gnConnection *conn
)
{
    if (!conn) {
        gnInfo(server->logger, "New connection request received");
        if (__gnServer_accept(server) != GNEVTOK) {
            gnError(server->logger, "Connection request declined");
        }
    } else {
        gnInfo(server->logger, "Data received");
        switch (__gnServer_receiveData(server, conn)) {
            case GNEVTERR:
                gnError(server->logger, "Connection [%d]: Error while receiving data", conn->id);
                break;
            case GNEVTKICK:
                gnServer_kick(server, conn);
                return GNEVTKICK;
            default:
                break;
        }
    }
    return GNEVTOK;
}
