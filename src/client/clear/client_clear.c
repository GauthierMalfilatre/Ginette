/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Clear client structure
*/
#include "gnet/callback/callback.h"
#include "gnet/client/client.h"
#include <arpa/inet.h>
#include <stddef.h>
#include <sys/socket.h>
#include <unistd.h>
#include "../client.h"

void gnClient_clear(
    gnClient *client
)
{
    if (!client) {
        return;
    }
    if (client->fd != -1) {
        close(client->fd);
        client->fd = -1;
    }
}
