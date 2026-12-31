/*
** FREE PROJECT, 2026
** GNET
** File description:
** Send message to a connection
*/
#include "../connection.h"
#include "gnet/macros/errdef.h"
#include "gnet/macros/types.h"
#include <stddef.h>
#include <sys/epoll.h>

int gnConnection_setEvents(
    gnConnection *conn,
    uint32_t events
)
{
    struct epoll_event ev;

    if (!conn) {
        return GNEVTARGS;
    }
    // NOTE: In UDP, conn->fd is the server socket, so data.ptr stays NULL
    ev.events = events;
    ev.data.ptr = (conn->flags & gnUDP) ? NULL : conn;
    if (epoll_ctl(conn->epollfd, EPOLL_CTL_MOD, conn->fd, &ev) == -1) {
        return GNEVTNET;
    }
    return GNEVTOK;
}
