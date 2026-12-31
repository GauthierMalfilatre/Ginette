/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Is the server running ??
*/
#include "gnet/macros/types.h"
#include "gnet/server/server.h"
#include <stdbool.h>
#include "../server.h"

KN_API
gnBool gnServer_isRunning(
    const gnServer *server
)
{
    if (!server)
        return false;
    return server->running;
}
