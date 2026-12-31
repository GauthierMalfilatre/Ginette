/*
** FREE PROJECT, 2026
** GNET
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

GN_API
gnClient *gnClient_create(
    gnFlags flags
)
{
    gnClient *client = NULL;

    client = calloc(1, sizeof(gnClient));
    if (!client) {
        return NULL;
    }
    if (gnClient_init(client, flags) != GNEVTOK) {
        gnClient_destroy(client);
        return NULL;
    }
    return client;
}
