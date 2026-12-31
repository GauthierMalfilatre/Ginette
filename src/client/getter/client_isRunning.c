/*
** FREE PROJECT, 2026
** GNET
** File description:
** Run the client
*/
#include "gnet/callback/callback.h"
#include "gnet/client/client.h"
#include "../client.h"
#include "gnet/macros/types.h"

GN_API
gnBool gnClient_isRunning(
    gnClient *client
)
{
    return (client && client->running);
}
