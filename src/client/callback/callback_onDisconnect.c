/*
** FREE PROJECT, 2026
** GNET
** File description:
** Set onDisconection callback
*/
#include "gnet/macros/errdef.h"
#include "gnet/callback/callback.h"
#include "gnet/client/client.h"
#include "../client.h"

GN_API
int gnClient_setOnDisconnect(
    gnClient *client,
    gnClient_OnDisconnect_t callback
)
{
    if (!client) {
        return GNEVTARGS;
    }
    client->onDisconnect = callback;
    return GNEVTOK;
}
