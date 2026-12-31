/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Run the client
*/
#include "gnet/client/client.h"
#include "gnet/macros/errdef.h"
#include <arpa/inet.h>
#include <string.h>
#include <stdint.h>
#include <sys/socket.h>
#include "client.h"
#include "gnet/macros/types.h"
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>

KN_API
int gnClient_connect(
    gnClient *client,
    const char *ip,
    uint16_t port
)
{
    int type = SOCK_STREAM;
    int flags;

    if (!client || !ip || port == 0) {
        return KNEVTARGS;
    }
    gnInfo(client->logger, "Connecting on %s:%d", ip, port);
    if (client->flags & gnUDP) {
        type = SOCK_DGRAM;
    }
    client->fd = socket(AF_INET, type, 0);
    if (client->fd == -1) {
        gnError(client->logger, "Error while creating socket");
        return KNEVTNET;
    }
    flags = fcntl(client->fd, F_GETFL, 0);
    if (flags != -1) {
        fcntl(client->fd, F_SETFL, flags | O_NONBLOCK);
    }
    client->addr.sin_family = AF_INET;
    client->addr.sin_port = htons(port);
    if (inet_pton(AF_INET, (!strcmp(ip, "localhost")) ? "127.0.0.1" : ip, &client->addr.sin_addr) != 1) {
        gnError(client->logger, "Error while processing ip");
        close(client->fd);
        return KNEVTNET;
    }
    if (connect(client->fd, (struct sockaddr *)&client->addr, sizeof(client->addr)) == -1) {
        if (errno != EINPROGRESS) {
            gnError(client->logger, "Error while connecting");
            close(client->fd);
            return KNEVTNET;
        }
    }
    if (client->onConnection) {
        client->onConnection(client);
    }
    return KNEVTOK;
}
