/*
** FREE PROJECT, 2026
** GNET
** File description:
** Get logging data
*/
#include "gnet/callback/callback.h"
#include "gnet/client/client.h"
#include "../client.h"
#include "gnet/macros/types.h"
#include <stdio.h>

GN_API
void gnClient_setLogLevel(
    gnClient *client,
    gnLogLevel level
)
{
    if (!client) {
        return;
    }
    client->logger.log_level = level;
}

GN_API
void gnClient_setLogOutput(
    gnClient *client,
    FILE *output
)
{
    if (!client) {
        return;
    }
    client->logger.out = output;
}
