/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Get server logs related
*/
#include "gnet/callback/callback.h"
#include "gnet/macros/types.h"
#include "gnet/server/server.h"
#include "../server.h"
#include <stdio.h>

KN_API
gnLogLevel gnServer_getLogLevel(
    const gnServer *server
)
{
    if (!server)
        return gnLogNone;
    return server->logger.log_level;
}

FILE *gnServer_getLogOutput(
    const gnServer *server
)
{
    if (!server)
        return NULL;
    return server->logger.out;
}
