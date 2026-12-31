/*
** FREE PROJECT, 2026
** GNET
** File description:
** Set onConnect callback
*/
#include "gnet/macros/errdef.h"
#include "gnet/callback/callback.h"
#include "gnet/server/server.h"
#include "../server.h"

GN_API
int gnServer_setOnConnect(
    gnServer *server,
    gnServer_OnConnect_t callback
)
{
    if (!server) {
        return GNEVTARGS;
    }
    server->onConnection = callback;
    return GNEVTOK;
}
