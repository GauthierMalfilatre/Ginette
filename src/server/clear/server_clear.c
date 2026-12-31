/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Clear the server
*/
#include "gnet/macros/types.h"
#include "gnet/server/server.h"
#include <unistd.h>
#include "../pool/pool.h"
#include "../server.h"
#include "gnet/utils/hashmap/hashmap.h"

void gnServer_clear(
    gnServer *server
)
{
    if (!server) {
        return;
    }
    if (server->fd != -1) {
        close(server->fd);
    }
    if (server->onDestroyHook) {
        server->onDestroyHook(server);
    }
    gnPool_clear(&server->pool);
}
