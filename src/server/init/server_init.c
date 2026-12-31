/*
** FREE PROJECT, 2026
** GNET
** File description:
** Init the server
*/
#include "gnet/macros/errdef.h"
#include "gnet/callback/callback.h"
#include "../pool/pool.h"
#include "../server.h"
#include "gnet/macros/types.h"
#include <arpa/inet.h>
#include <gnet/utils/hashmap/hashmap.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
#include "../pool/pool.h"
#include "../hooks/tcp/tcp.h"
#include "../hooks/udp/udp.h"

static int __gnServer_nonBlocking(
    int fd
)
{
    int flags;

    flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1) {
        return GNEVTNET;
    }
    flags = flags | O_NONBLOCK;
    if (fcntl(fd, F_SETFL, flags) == -1) {
        return GNEVTNET;
    }
    return GNEVTOK;
}

static int __gnServer_bind(
    gnServer *server,
    gnPort port
)
{
    int opt = 1;
    struct sockaddr_in addr;
    socklen_t len = sizeof(addr);

    server->addr.sin_family = AF_INET;
    server->addr.sin_port = htons(port);
    server->addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (setsockopt(server->fd, SOL_SOCKET, SO_REUSEADDR,
        &opt, sizeof(opt)) == -1) {
        return GNEVTNET;
    }
    if (bind(server->fd, (const struct sockaddr *)&server->addr,
        sizeof(server->addr)) == -1) {
        return GNEVTNET;
    }
    if (getsockname(server->fd, (struct sockaddr *)&addr, &len) == -1) {
        return GNEVTNET;
    }
    if (inet_ntop(AF_INET, &addr.sin_addr, server->ip,
        INET_ADDRSTRLEN) == NULL) {
        return GNEVTNET;
    }
    return GNEVTOK;
}

static void __gnServer_basics(
    gnServer *server,
    gnFlags flags
)
{
    server->flags = flags;
    server->running = true;
    server->pool.epollfd = -1;
    server->onConnection = NULL;
    server->onWrite = NULL;
    server->onRead = NULL;
    server->onDisconnect = NULL;
    server->logger = (gnLoggerData){
        .out = NULL,
        .log_level = gnLogNone,
    };
}

static void __gnServer_initHooks(
    gnServer *server
)
{
    if (server->flags & gnTCP) {
        server->connection_timeout = 180000;
        server->onPollinHook  = &gnServer_tcpPollinHook;
        server->onPolloutHook = &gnServer_tcpPolloutHook;
        server->onCleanupHook = &gnServer_tcpCleanupHook;
        server->onDestroyHook = NULL;
    } else if (server->flags & gnUDP) {
        server->connection_timeout = 30000;
        server->onPollinHook  = &gnServer_udpPollinHook;
        server->onPolloutHook = &gnServer_udpPolloutHook;
        server->onCleanupHook = &gnServer_udpCleanupHook;
        server->onDestroyHook = &gnServer_udpDestroyHook;
    }
}

int gnServer_init(
    gnServer *server,
    gnPort port,
    gnFlags flags
)
{
    // NOTE: By default, protocol is TCP
    int type = SOCK_STREAM;

    if (!server)
        return GNEVTERR;

    __gnServer_basics(server, flags);
    __gnServer_initHooks(server);

    if (flags & gnTCP && flags & gnUDP) {
        return GNEVTARGS;
    }
    if (flags & gnTCP) type = SOCK_STREAM;
    else if (flags & gnUDP) type = SOCK_DGRAM;

    server->fd = socket(AF_INET, type, 0);

    if (server->fd == -1) {
        return GNEVTNET;
    }

    if (__gnServer_nonBlocking(server->fd) != GNEVTOK) {
        close(server->fd);
        return GNEVTNET;
    }

    if (__gnServer_bind(server, port) != GNEVTOK) {
        close(server->fd);
        return GNEVTNET;
    }

    if (type == SOCK_STREAM) {
        if (listen(server->fd, SOMAXCONN) == -1) {
            close(server->fd);
            return GNEVTNET;
        }
    }

    if (gnPool_init(&server->pool) != GNEVTOK) {
        close(server->fd);
        return GNEVTERR;
    }

    if (server->flags & gnUDP) {
        server->on_udp.connections = gnMap_create(gnMap_basicHash, 8);
        if (!server->on_udp.connections) {
            gnPool_clear(&server->pool);
            close(server->fd);
            return GNEVTMEM;
        }
    }

    // NOTE: The server is registered with a NULL connection (data.ptr)
    if (gnPool_registerFd(&server->pool, server->fd, NULL, EPOLLIN) != GNEVTOK) {
        gnPool_clear(&server->pool);
        close(server->fd);
        return GNEVTNET;
    }
    return GNEVTOK;
}
