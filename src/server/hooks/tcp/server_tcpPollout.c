/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Server tcp pollout hook
*/
#include <stddef.h>
#include <sys/epoll.h>
#include "gnet/macros/errdef.h"
#include "../../server.h"
#include "../../../connection/connection.h"
#include "../../pool/pool.h"

int gnServer_tcpPolloutHook(
    gnServer* server,
    gnConnection *conn
)
{
    uint8_t tmp[KNBUFFSIZ] = {};
    size_t usage = gnRBuff_usage(conn->out_buff);

    gnInfo(server->logger, "Connection [%d]: Attempting to send some data", conn->id);
    gnRBuff_peek(conn->out_buff, tmp, usage);
    ssize_t sends = send(conn->fd, tmp, usage, MSG_NOSIGNAL);
    if (sends > 0) {
        gnRBuff_pop(conn->out_buff, NULL, sends);
        gnInfo(server->logger, "Connection [%d]: sent %zu bytes, remaining: %zu bytes.", conn->id, (size_t)sends, gnRBuff_usage(conn->out_buff));
        if (gnRBuff_isEmpty(conn->out_buff)) {
            gnConnection_setEvents(conn, EPOLLIN);
            if (server->onWrite) {
                server->onWrite(conn);
            }
        }
    } else {
        gnError(server->logger, "Connection [%d]: Failed to send data, remaining: %zu bytes.", conn->id, gnRBuff_remaining(conn->out_buff));
    }
    return KNEVTOK;
}
