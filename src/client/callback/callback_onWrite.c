/*
** FREE PROJECT, 2026
** GNET
** File description:
** Set onWrite callback
*/
#include "gnet/macros/errdef.h"
#include "gnet/callback/callback.h"
#include "gnet/client/client.h"
#include "../client.h"

GN_API
int gnClient_setOnWrite(
    gnClient *client,
    gnClient_OnWrite_t callback
)
{
    if (!client) {
        return GNEVTARGS;
    }
    client->onWrite = callback;
    return GNEVTOK;
}
