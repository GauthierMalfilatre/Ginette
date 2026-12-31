/*
** FREE PROJECT, 2026
** GNET
** File description:
** Init the server
*/
#include "gnet/callback/callback.h"
#include "../server.h"
#include "gnet/macros/optimization.h"

GN_API
void gnServer_setUserPtr(
    gnServer *server,
    void *user_ptr
)
{
    if (!server)
        return;
    server->user_ptr = user_ptr;
}
