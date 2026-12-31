/*
** FREE PROJECT, 2026
** GNET
** File description:
** Run the client
*/
#include "gnet/callback/callback.h"
#include "gnet/client/client.h"
#include "gnet/macros/errdef.h"
#include "gnet/macros/optimization.h"
#include "gnet/macros/types.h"
#include "gnet/utils/rbuff/rbuff.h"
#include <stdbool.h>
#include <stddef.h>
#include <netinet/in.h>
#include <sys/poll.h>
#include <sys/socket.h>
#include <unistd.h>
#include "client.h"

static int __gnClient_onPollout(
    gnClient *client
)
{
    uint8_t kronkbuffer[GNBUFFSIZ] = {};
    size_t usage = gnRBuff_usage(client->buff);

    if (usage == 0) return GNEVTOK;

    gnInfo(client->logger, "Attempting to send some data from ring buffer");
    gnRBuff_peek(client->buff, kronkbuffer, usage);
    ssize_t sends = send(client->fd, kronkbuffer, usage, MSG_NOSIGNAL);
    if (sends > 0) {
        gnRBuff_pop(client->buff, NULL, sends);
        gnInfo(client->logger, "Sent %zu bytes, remaining: %zu bytes.", (size_t)sends, gnRBuff_usage(client->buff));
        if (gnRBuff_isEmpty(client->buff)) {
            if (client->onWrite) {
                client->onWrite(client);
            }
        }
    } else {
        gnWarn(client->logger, "Failed to send data or buffer full, remaining: %zu bytes.", gnRBuff_usage(client->buff));
    }
    return GNEVTOK;
}

GN_API
GN_HOT
int gnClient_runOnce(
    gnClient *client,
    ssize_t timeout
)
{
    struct pollfd p;
    int status = 0;

    if (!client) {
        return GNEVTARGS;
    }
    p = (struct pollfd){client->fd, client->events, 0};
    if (!gnRBuff_isEmpty(client->buff)) {
        p.events |= POLLOUT;
    }
    status = poll(&p, 1, timeout);
    if (status == -1) {
        return GNEVTNET;
    }
    if (p.revents & POLLIN) {
        gnInfo(client->logger, "Data received");
        gnClient_receiveData(client);
    }
    if (p.revents & POLLOUT) {
        __gnClient_onPollout(client);
    }
    if (p.revents & (POLLHUP | POLLERR | POLLNVAL)) {
        if (client->onDisconnect) {
            client->onDisconnect(client);
        }
        client->running = false;
        return GNEVTKICK;
    }
    return GNEVTOK;
}

GN_API
int gnClient_run(
    gnClient *client
)
{
    int res;

    if (!client) {
        return GNEVTARGS;
    }
    gnInfo(client->logger, "Cient (mode=%s) running",
        (client->flags & gnTCP) ? "TCP" : "UDP");
    while (client->running) {
        res = gnClient_runOnce(client, -1);
        if (res == GNEVTKICK) {
            break;
        }
        if (res != GNEVTOK) {
            return GNEVTERR;
        }
    }
    return GNEVTOK;
}
