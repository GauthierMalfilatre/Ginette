/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Init the server
*/
#include "gnet/callback/callback.h"
#include "../server.h"
#include "gnet/macros/optimization.h"
#include "gnet/utils/monotonic.h"

KN_API
void gnServer_setConnectionTimeout(gnServer *server, timestamp time)
{
    if (!server) {
        return;
    }
    server->connection_timeout = time;
}
