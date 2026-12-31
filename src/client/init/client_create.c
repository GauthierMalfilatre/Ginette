/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Create client structure
*/
#include "gnet/callback/callback.h"
#include "gnet/client/client.h"
#include "gnet/macros/errdef.h"
#include <arpa/inet.h>
#include <stdlib.h>
#include <stddef.h>
#include <sys/socket.h>
#include <unistd.h>
#include "../client.h"
#include "gnet/macros/types.h"

KN_API
gnClient *gnClient_create(
    gnFlags flags
)
{
    gnClient *client = NULL;

    client = calloc(1, sizeof(gnClient));
    if (!client) {
        return NULL;
    }
    if (gnClient_init(client, flags) != KNEVTOK) {
        gnClient_destroy(client);
        return NULL;
    }
    return client;
}
