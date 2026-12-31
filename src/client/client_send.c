/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Send data to server
*/
#include "gnet/callback/callback.h"
#include "gnet/macros/errdef.h"
#include "gnet/utils/rbuff/rbuff.h"
#include <asm-generic/errno-base.h>
#include <asm-generic/errno.h>
#include <errno.h>
#include <stddef.h>
#include <sys/poll.h>
#include <sys/socket.h>
#include <unistd.h>
#include "gnet/client/client.h"
#include "client.h"

KN_API
int gnClient_sendServer(
    gnClient *client,
    const void *data,
    size_t size
)
{
    if (!client || !data || size == 0) {
        return KNEVTARGS;
    }
    ssize_t written = 0;
    const uint8_t *byte_ptr = (const uint8_t *)data;
    if (client->flags & gnUDP) {
        // A datagram is sent whole, now, or dropped when the socket is full (see gnConnection_udpSendHook)
        written = send(client->fd, data, size, MSG_NOSIGNAL);
        if (written == -1 && errno != EAGAIN && errno != EWOULDBLOCK) {
            return KNEVTKICK;
        }
        return KNEVTOK;
    }
    if (gnRBuff_isEmpty(client->buff)) {
        written = send(client->fd, data, size, MSG_NOSIGNAL);
        if (written > 0) {
            if ((size_t)written == size) {
                return KNEVTOK;
            }
        } else if (written == -1) {
            if (errno != EAGAIN && errno != EWOULDBLOCK)  {
                return KNEVTKICK;
            }
            written = 0;
        }
    }
    size_t remaining = size - written;
    if (gnRBuff_remaining(client->buff) < remaining) {
        return KNEVTKICK;
    }
    if (gnRBuff_push(client->buff, byte_ptr + written, remaining) == -1) {
        return KNEVTERR;
    }
    
    client->events |= POLLOUT;
    return KNEVTOK;
}
