/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Clear pool
*/
#include "pool.h"
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include "../../connection/connection.h"

void gnPool_clear(
    gnPool *pool
)
{
    if (!pool) {
        return;
    }
    if (pool->conns) {
        for (size_t i = 0; i < pool->count; ++i){
            gnConnection_destroy(pool->conns[i]);
        }
        free(pool->conns);
        pool->conns = NULL;
    }
    if (pool->epollfd != -1) {
        close(pool->epollfd);
        pool->epollfd = -1;
    }
    pool->count = 0;
    pool->size = 0;
}
