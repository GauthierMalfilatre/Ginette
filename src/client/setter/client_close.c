/*
** FREE PROJECT, 2026
** GNET
** File description:
** et client data
*/
#include "gnet/callback/callback.h"
#include "gnet/client/client.h"
#include "gnet/macros/types.h"
#include <stdbool.h>
#include "../client.h"

GN_API
void gnClient_close(
    gnClient *client
)
{
    if (!client) {
        return;
    }
    client->running = gnFalse;
}
