/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Run the client
*/
#include "gnet/callback/callback.h"
#include "gnet/client/client.h"
#include "../client.h"
#include "gnet/macros/types.h"

KN_API
gnBool gnClient_isRunning(
    gnClient *client
)
{
    return (client && client->running);
}
