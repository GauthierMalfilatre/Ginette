/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Server udp pollout hook
*/
#include "../../server.h"
#include "gnet/callback/callback.h"
#include "gnet/macros/errdef.h"
#include "gnet/macros/optimization.h"
#include <netinet/in.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include "gnet/utils/hashmap/hashmap.h"
#include "gnet/utils/rbuff/rbuff.h"
#include "../../../connection/connection.h"

typedef struct {

    gnServer *server;
    gnBool packets_remaining;

} gnPolloutContext;

static void __pollout(
    uint64_t key KN_UNUSED,
    void* value,
    void* arg
)
{
    gnConnection *conn = (gnConnection *)value;
    gnPolloutContext *ctx = (gnPolloutContext *)arg;
    gnServer* server = ctx->server;
    uint8_t tmp[KNBUFFSIZ] = {};
    size_t usage = gnRBuff_usage(conn->out_buff);

    if (usage == 0)
        return;
    gnInfo(server->logger, "Client [%zu] (%s:%d): Attempting to send some data", conn->id, conn->ip, conn->port);
    gnRBuff_peek(conn->out_buff, tmp, usage);
    ssize_t sends = sendto(server->fd, tmp, usage, MSG_NOSIGNAL, (struct sockaddr *)&conn->addr, conn->addr_length);
    if (sends > 0) {
        gnRBuff_pop(conn->out_buff, NULL, sends);
        gnInfo(server->logger, "Client [%zu]: sent %zu bytes, remaining: %zu bytes.", conn->id, (size_t)sends, gnRBuff_usage(conn->out_buff));
        
        if (gnRBuff_isEmpty(conn->out_buff)) {
            if (server->onWrite)
                server->onWrite(conn);
        } else {
            ctx->packets_remaining = true;
        }
    } else {
        gnError(server->logger, "Client [%zu]: Failed to send data.", conn->id);
        ctx->packets_remaining = true;
    }
}

int gnServer_udpPolloutHook(
    gnServer* server,
    gnConnection *evtconn KN_UNUSED
)
{
    gnPolloutContext ctx = { .server = server, .packets_remaining = false };

    if (!server->on_udp.connections) {
        return KNEVTOK;
    }
    gnMap_foreach(server->on_udp.connections, &__pollout, &ctx);
    if (!ctx.packets_remaining) {
        gnPool_modifyFd(&server->pool, server->fd, NULL, EPOLLIN);
    }
    return KNEVTOK;
}
