/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Destroy the server
*/
#include "gnet/server/server.h"
#include <stdlib.h>
#include <unistd.h>
#include "../server.h"

KN_API
void gnServer_destroy(
    gnServer *server
)
{
    if (!server) {
        return;
    }
    gnServer_clear(server);
    free(server);
}
