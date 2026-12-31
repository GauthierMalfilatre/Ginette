/*
** FREE PROJECT, 2026
** GNET
** File description:
** Stop the server
*/
#include "gnet/callback/callback.h"
#include "../server.h"
#include "gnet/macros/optimization.h"
#include <stdbool.h>

GN_API
void gnServer_stop(
    gnServer *server
)
{
    if (!server)
        return;
    server->running = false;
}
