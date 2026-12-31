/*
** FREE PROJECT, 2026
** GNET
** File description:
** Init poolfd
*/
#include "gnet/connection/connection.h"
#include "gnet/macros/errdef.h"
#include "pool.h"
#include <stdlib.h>
#include <unistd.h>
#include <sys/epoll.h>

int gnPool_init(
    gnPool *pool
)
{
    if (!pool) {
        return GNEVTARGS;
    }
    pool->count = 0;
    pool->size = 1;
    pool->conns = calloc(pool->size, sizeof(gnConnection *));
    if (!pool->conns) {
        return GNEVTMEM;
    }
    pool->conns[0] = NULL;
    pool->epollfd = epoll_create1(EPOLL_CLOEXEC);
    if (pool->epollfd == -1) {
        free(pool->conns);
        pool->conns = NULL;
        return GNEVTNET;
    }
    return GNEVTOK;
}
