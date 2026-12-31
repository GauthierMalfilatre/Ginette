/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Server udp pollin hook
*/
#include "../../server.h"
#include "gnet/macros/errdef.h"
#include "gnet/macros/optimization.h"
#include <stddef.h>
#include "../../../connection/connection.h"
#include "gnet/utils/monotonic.h"
#include "../../../server/server.h"

int gnServer_udpPollinHook(
    gnServer* server,
    gnConnection *evtconn KN_UNUSED
)
{
    struct sockaddr_in addr = {};
    socklen_t addr_len = sizeof(addr);
    uint8_t buffer[KNBUFFSIZ] = {0};
    gnConnection *conn = NULL;
    ssize_t reads = recvfrom(server->fd, buffer, sizeof(buffer),
        0, (struct sockaddr *)&addr, &addr_len);

    if (reads < 0) {
        return KNEVTOK;
    }
    uint64_t key = ((uint64_t)addr.sin_addr.s_addr << 32 | (uint64_t)addr.sin_port);
    conn = gnMap_search(server->on_udp.connections, key);
    if (!conn) {
        conn = gnConnection_create(&addr, server->flags);
        if (!conn)
            return KNEVTMEM;
        conn->fd = server->fd;
        conn->epollfd = server->pool.epollfd;
        if (gnMap_insert(server->on_udp.connections, key,
            conn, (gnMapDeleter)&gnConnection_destroy) == -1)
            return KNEVTERR;
        if (server->onConnection)
            server->onConnection(server, conn);
    }
    conn->last_data = monotonic();
    if (server->onRead)
        server->onRead(conn, buffer, (size_t)reads);
    return KNEVTOK;
}
