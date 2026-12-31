/*
** FREE PROJECT, 2026
** GNET
** File description:
** Set onRead callback
*/
#include "gnet/macros/errdef.h"
#include "gnet/callback/callback.h"
#include "gnet/server/server.h"
#include "../server.h"

GN_API
int gnServer_setOnRead(
    gnServer *server,
    gnServer_OnRead_t callback)
{
    if (!server) {
        return GNEVTARGS;
    }
    server->onRead = callback;
    return GNEVTOK;
}
