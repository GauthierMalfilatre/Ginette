/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Set onRead callback
*/
#include "gnet/macros/errdef.h"
#include "gnet/callback/callback.h"
#include "gnet/client/client.h"
#include "../client.h"

KN_API
int gnClient_setOnRead(
    gnClient *client,
    gnClient_OnRead_t callback
)
{
    if (!client) {
        return KNEVTARGS;
    }
    client->onRead = callback;
    return KNEVTOK;
}
