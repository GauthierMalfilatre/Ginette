/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Destroy client structure
*/
#include "gnet/callback/callback.h"
#include "gnet/client/client.h"
#include <stdlib.h>
#include "../client.h"

KN_API
void gnClient_destroy(
    gnClient *client
)
{
    if (!client) {
        return;
    }
    gnClient_clear(client);
    free(client);
}
