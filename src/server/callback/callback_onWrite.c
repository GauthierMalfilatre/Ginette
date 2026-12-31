/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Set onWrite callback
*/
#include "gnet/macros/errdef.h"
#include "gnet/callback/callback.h"
#include "gnet/server/server.h"
#include "../server.h"

KN_API
int gnServer_setOnWrite(
    gnServer *server,
    gnServer_OnWrite_t callback
)
{
    if (!server) {
        return KNEVTARGS;
    }
    server->onWrite = callback;
    return KNEVTOK;
}
