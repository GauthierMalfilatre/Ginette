/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Accept a new connection
*/
#include "../connection.h"
#include "gnet/callback/callback.h"
#include "gnet/connection/connection.h"
#include "gnet/server/server.h"
#include <fcntl.h>
#include <gnet/macros/types.h>
#include <stdbool.h>
#include <stddef.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include "arpa/inet.h"
#include "gnet/utils/monotonic.h"
#include "gnet/utils/rbuff/rbuff.h"
#include "../../server/server.h"
#include "../hooks/tcp/tcp.h"
#include "../hooks/udp/udp.h"

static void __gnConnection_statics(
    gnConnection *conn
)
{
    static size_t id = 0;

    conn->addr_length = sizeof(conn->addr);
    conn->fd = -1;
    conn->epollfd = -1;
    conn->port = ntohs(conn->addr.sin_port);
    conn->id = id++;
    conn->last_data = monotonic();
    conn->disconnected = false;
}

static void __gnConnection_hooks(
    gnConnection *conn
)
{
    conn->sendHook = NULL;
    if (conn->flags & gnTCP) {
        conn->sendHook = &gnConnection_tcpSendHook;
    } else if (conn->flags & gnUDP) {
        conn->sendHook = &gnConnection_udpSendHook;
    }
}

gnConnection *gnConnection_create(
    const struct sockaddr_in* addr,
    gnFlags flags
)
{
    gnConnection *conn = calloc(1, sizeof(gnConnection));

    if (!conn)
        return NULL;
    conn->flags = flags;
    conn->addr = *addr;
    __gnConnection_statics(conn);
    __gnConnection_hooks(conn);
    inet_ntop(AF_INET, &conn->addr.sin_addr, conn->ip, INET_ADDRSTRLEN);
    conn->out_buff = gnRBuff_create(KNBUFFSIZ);
    if (!conn->out_buff) {
        gnConnection_destroy(conn);
        return NULL;
    }
    return conn;
}
