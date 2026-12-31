/*
** FREE PROJECT, 2026
** GNET
** File description:
** Set the logging, on or off.
*/
#include "gnet/callback/callback.h"
#include "gnet/macros/optimization.h"
#include "gnet/macros/types.h"
#include <stdarg.h>
#include <stdbool.h>
#include "../server.h"

GN_API
void gnServer_setLogLevel(
    gnServer *server,
    gnLogLevel level
)
{
    if (!server || level < gnLogTrace || level > gnLogFatal) {
        return;
    }
    server->logger.log_level = level;
}

GN_API
void gnServer_setLogOutput(
    gnServer *server,
    FILE *output
)
{
    if (!server) {
        return;
    }
    server->logger.out = output;
}
