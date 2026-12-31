/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Set onConnect callback
*/
#include "gnet/macros/errdef.h"
#include "gnet/callback/callback.h"
#include "gnet/server/server.h"
#include "../server.h"

KN_API
int gnServer_setOnConnect(
    gnServer *server,
    gnServer_OnConnect_t callback
)
{
    if (!server) {
        return KNEVTARGS;
    }
    server->onConnection = callback;
    return KNEVTOK;
}
