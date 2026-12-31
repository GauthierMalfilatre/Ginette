/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Create the server
*/
#include "gnet/macros/errdef.h"
#include "gnet/callback/callback.h"
#include "gnet/macros/types.h"
#include "gnet/server/server.h"
#include <stddef.h>
#include <stdlib.h>
#include "../server.h"

KN_API
gnServer *gnServer_create(
    gnPort port,
    gnFlags flags
)
{
    gnServer *server = calloc(1, sizeof(gnServer));

    if (!server) {
        return NULL;
    }
    if (gnServer_init(server, port, flags) != KNEVTOK) {
        gnServer_destroy(server);
        return NULL;
    }
    return server;
}
