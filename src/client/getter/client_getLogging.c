/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Get logging data
*/
#include "gnet/callback/callback.h"
#include "gnet/client/client.h"
#include "../client.h"
#include "gnet/macros/types.h"

KN_API
gnLogLevel gnClient_getLogLevel(
    const gnClient *client
)
{
    if (!client) {
        return gnLogNone;
    }
    return client->logger.log_level;
}

KN_API
FILE* gnClient_getLogOutput(
    const gnClient *client
)
{
    if (!client) {
        return NULL;
    }
    return client->logger.out;
}
