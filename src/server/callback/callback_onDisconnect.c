/*
** FREE PROJECT, 2026
** GNET
** File description:
** Set onDisconection callback
*/
#include "gnet/macros/errdef.h"
#include "gnet/callback/callback.h"
#include "gnet/server/server.h"
#include "../server.h"

GN_API
int gnServer_setOnDisconnect(
    gnServer *server,
    gnServer_OnDisconnect_t callback
)
{
    if (!server) {
        return GNEVTARGS;
    }
    server->onDisconnect = callback;
    return GNEVTOK;
}
