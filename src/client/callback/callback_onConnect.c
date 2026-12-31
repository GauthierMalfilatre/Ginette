/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Set onConnect callback (for client)
*/
#include "gnet/client/client.h"
#include "gnet/macros/errdef.h"
#include "gnet/callback/callback.h"
#include "../client.h"

KN_API
int gnClient_setOnConnect(
    gnClient *client,
    gnClient_OnConnect_t callback
)
{
    if (!client) {
        return KNEVTARGS;
    }
    client->onConnection = callback;
    return KNEVTOK;
}
