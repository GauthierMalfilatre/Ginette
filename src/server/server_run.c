/*
** FREE PROJECT, 2026
** GNET
** File description:
** Run the server. main loop.
*/
#include "gnet/macros/errdef.h"
#include "gnet/callback/callback.h"
#include "gnet/macros/optimization.h"
#include "gnet/macros/types.h"
#include "gnet/server/server.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <sys/types.h>
#include "server.h"

GN_HOT
static int __gnServer_processEvents(
    gnServer *server,
    const struct epoll_event *events,
    int nfds
)
{
    gnConnection *conn;
    int status;

    for (int i = 0; i < nfds; ++i) {
        // NOTE: NULL means the server socket
        conn = events[i].data.ptr;
        if (events[i].events & (EPOLLIN | EPOLLHUP | EPOLLERR) &&
            server->onPollinHook) {
            status = server->onPollinHook(server, conn);
            if (status == GNEVTKICK) {
                continue;
            }
            if (status != GNEVTOK) {
                return GNEVTERR;
            }
        }
        if (events[i].events & EPOLLOUT &&
            server->onPolloutHook &&
            server->onPolloutHook(server, conn) != GNEVTOK) {
            return GNEVTERR;
        }
    }
    return GNEVTOK;
}

GN_HOT
GN_API
int gnServer_runOnce(
    gnServer *server,
    ssize_t timeoutMs
)
{
    struct epoll_event events[GN_MAX_EVENTS];
    int nfds;

    if (!server) {
        return GNEVTARGS;
    }
    nfds = epoll_wait(server->pool.epollfd, events, GN_MAX_EVENTS, (int)timeoutMs);
    if (nfds == -1) {
        return GNEVTNET;
    }
    if (__gnServer_processEvents(server, events, nfds) != GNEVTOK) {
        return GNEVTERR;
    }
    if (server->onCleanupHook) {
        server->onCleanupHook(server);
    }
    return GNEVTOK;
}

GN_API
int gnServer_run(
    gnServer *server
)
{
    if (!server) {
        return GNEVTARGS;
    }
    gnInfo(server->logger, "Server (mode=%s) running on %s:%d",
        (server->flags & gnTCP) ? "TCP" : "UDP",
        gnServer_getIp(server),
        gnServer_getPort(server)
    );
    while (server->running) {
        if (gnServer_runOnce(server, -1) != GNEVTOK) {
            gnFatal(server->logger, "Unexpected fatal error encountered, exiting...");
            break;
        }
    }
    return GNEVTOK;
}
