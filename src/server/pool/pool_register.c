/*
** FREE PROJECT, 2026
** GNET
** File description:
** Register an fd for the server's pool
*/
#include "gnet/connection/connection.h"
#include "gnet/macros/errdef.h"
#include "gnet/macros/types.h"
#include "pool.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/epoll.h>
#include "../../connection/connection.h"

static int __gnPool_ensureCapacity(
    gnPool *pool,
    size_t size
)
{
    if (!pool) {
        return GNEVTARGS;
    }
    while (pool->size < size) {
        pool->conns = realloc(pool->conns, sizeof(gnConnection *) * pool->size * 2);
        if (pool->conns == NULL)
            return GNEVTMEM;
        memset(&pool->conns[pool->size], 0, sizeof(gnConnection *) * pool->size);
        pool->size *= 2;
    }
    return GNEVTOK;
}

int gnPool_registerFd(
    gnPool *pool,
    gnSocket fd,
    gnConnection *conn,
    uint32_t events
)
{
    size_t new_count = 0;
    struct epoll_event ev = {
        .events = events,
        .data.ptr = conn,
    };

    if (!pool || fd == -1) {
        return GNEVTARGS;
    }
    new_count = pool->count + 1;
    int err = __gnPool_ensureCapacity(pool, new_count);
    if (err != GNEVTOK) {
        return err;
    }
    if (epoll_ctl(pool->epollfd, EPOLL_CTL_ADD, fd, &ev) == -1) {
        return GNEVTNET;
    }
    pool->conns[pool->count] = conn;
    if (conn) {
        conn->epollfd = pool->epollfd;
    }
    pool->count = new_count;
    return GNEVTOK;
}

int gnPool_modifyFd(
    gnPool *pool,
    gnSocket fd,
    gnConnection *conn,
    uint32_t events
)
{
    struct epoll_event ev = {
        .events = events,
        .data.ptr = conn,
    };

    if (!pool || fd == -1) {
        return GNEVTARGS;
    }
    if (epoll_ctl(pool->epollfd, EPOLL_CTL_MOD, fd, &ev) == -1) {
        return GNEVTNET;
    }
    return GNEVTOK;
}
