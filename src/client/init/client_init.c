/*
** FREE PROJECT, 2026
** GNET
** File description:
** Initialize client structure
*/
#include "gnet/callback/callback.h"
#include "gnet/client/client.h"
#include "gnet/macros/errdef.h"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <sys/poll.h>
#include <sys/socket.h>
#include "../client.h"
#include "gnet/macros/types.h"
#include "gnet/utils/rbuff/rbuff.h"

static void __gnClient_initStatic(
    gnClient *client
)
{
    client->onConnection = NULL;
    client->onRead = NULL;
    client->onWrite = NULL;
    client->onDisconnect = NULL;
    client->running = true;
    client->fd = -1;
    client->events = POLLIN;
    client->logger = (gnLoggerData){
        .log_level = gnLogNone,
        .out = NULL,
    };
}

int gnClient_init(
    gnClient *client,
    gnFlags flags
)
{
    if (!client) {
        return GNEVTARGS;
    }
    __gnClient_initStatic(client);
    client->flags = flags;
    client->buff = gnRBuff_create(GNBUFFSIZ);
    if (client->buff == NULL) {
        return GNEVTMEM;
    }
    return GNEVTOK;
}
