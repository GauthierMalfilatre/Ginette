/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Get the ip of the server (but useless asf)
*/
#include "gnet/callback/callback.h"
#include "gnet/macros/optimization.h"
#include "gnet/server/server.h"
#include "../server.h"

KN_API
const char *gnServer_getIp(
    const gnServer *server
)
{
    if (!server)
        return NULL;
    return server->ip;
}
