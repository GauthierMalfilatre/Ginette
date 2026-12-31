/*
** FREE PROJECT, 2026
** GNET
** File description:
** Init the server
*/
#include "gnet/callback/callback.h"
#include "gnet/server/server.h"
#include "../server.h"

GN_API
void *gnServer_getUserPtr(
    gnServer *server
)
{
    if (!server)
        return NULL;
    return server->user_ptr;
}
