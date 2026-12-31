/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Stop the server
*/
#include "gnet/callback/callback.h"
#include "../server.h"
#include "gnet/macros/optimization.h"
#include <stdbool.h>

KN_API
void gnServer_stop(
    gnServer *server
)
{
    if (!server)
        return;
    server->running = false;
}
