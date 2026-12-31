/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Receive data
*/
#include "gnet/callback/callback.h"
#include "gnet/connection/connection.h"
#include "../../pool/pool.h"
#include "../../server.h"
#include <stddef.h>
#include "../../../connection/connection.h"

void gnServer_kick(
    gnServer *server,
    gnConnection *conn
)
{
    if (!server || !conn)
        return;
    for (size_t i = 0; i < server->pool.count; i++) {
        if (server->pool.conns[i] == conn) {
            gnServer_kickAtIndex(server, i);
            return;
        }
    }
}

void gnServer_kickAtIndex(
    gnServer *server,
    size_t idx
)
{
    gnConnection *conn;

    if (!server || idx == 0 || idx >= server->pool.count)
        return;
    conn = server->pool.conns[idx];
    if (server->onDisconnect) {
        server->onDisconnect(server, conn);
    }
    gnInfo(server->logger, "Connection [%d]: Kicking...", conn->fd);
    // NOTE: Unregister before destroy, epoll needs the fd to be still open
    gnPool_unregisterAtIndex(&server->pool, idx);
    gnConnection_destroy(conn);
}
