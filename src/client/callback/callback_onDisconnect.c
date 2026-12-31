/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Set onDisconection callback
*/
#include "gnet/macros/errdef.h"
#include "gnet/callback/callback.h"
#include "gnet/client/client.h"
#include "../client.h"

KN_API
int gnClient_setOnDisconnect(
    gnClient *client,
    gnClient_OnDisconnect_t callback
)
{
    if (!client) {
        return KNEVTARGS;
    }
    client->onDisconnect = callback;
    return KNEVTOK;
}
