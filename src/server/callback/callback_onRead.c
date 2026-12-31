/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Set onRead callback
*/
#include "gnet/macros/errdef.h"
#include "gnet/callback/callback.h"
#include "gnet/server/server.h"
#include "../server.h"

KN_API
int gnServer_setOnRead(
    gnServer *server,
    gnServer_OnRead_t callback)
{
    if (!server) {
        return KNEVTARGS;
    }
    server->onRead = callback;
    return KNEVTOK;
}
