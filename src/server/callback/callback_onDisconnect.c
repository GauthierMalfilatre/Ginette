/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Set onDisconection callback
*/
#include "gnet/macros/errdef.h"
#include "gnet/callback/callback.h"
#include "gnet/server/server.h"
#include "../server.h"

KN_API
int gnServer_setOnDisconnect(
    gnServer *server,
    gnServer_OnDisconnect_t callback
)
{
    if (!server) {
        return KNEVTARGS;
    }
    server->onDisconnect = callback;
    return KNEVTOK;
}
