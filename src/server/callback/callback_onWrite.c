/*
** FREE PROJECT, 2026
** GNET
** File description:
** Set onWrite callback
*/
#include "gnet/macros/errdef.h"
#include "gnet/callback/callback.h"
#include "gnet/server/server.h"
#include "../server.h"

GN_API
int gnServer_setOnWrite(
    gnServer *server,
    gnServer_OnWrite_t callback
)
{
    if (!server) {
        return GNEVTARGS;
    }
    server->onWrite = callback;
    return GNEVTOK;
}
