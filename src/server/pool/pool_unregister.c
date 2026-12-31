/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Unregister an fd for the server's epoll
*/
#include "gnet/macros/errdef.h"
#include "gnet/macros/types.h"
#include "pool.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/epoll.h>
#include "../../connection/connection.h"

int gnPool_unregister(
    gnPool *pool,
    gnSocket fd
)
{
    if (!pool || fd == -1) {
        return KNEVTERR;
    }
    for (size_t i = 0; i < pool->count; ++i) {
        if (pool->conns[i] && pool->conns[i]->fd == fd) {
            return gnPool_unregisterAtIndex(pool, i);
        }
    }
    return KNEVTERR;
}

int gnPool_unregisterAtIndex(
    gnPool *pool,
    size_t index
)
{
    if (!pool || index == -1UL || index >= pool->count) {
        return KNEVTERR;
    }
    if (pool->conns[index] && pool->conns[index]->fd != -1) {
        epoll_ctl(pool->epollfd, EPOLL_CTL_DEL, pool->conns[index]->fd, NULL);
    }
    pool->conns[index] = pool->conns[pool->count - 1];
    pool->conns[pool->count - 1] = NULL;
    pool->count--;
    return KNEVTOK;
}
