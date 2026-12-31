/*
** FREE PROJECT, 2026
** GNET
** File description:
** Get the ip of the server (but useless asf)
*/
#include "gnet/callback/callback.h"
#include "gnet/macros/types.h"
#include "gnet/server/server.h"
#include <stdint.h>
#include <netinet/in.h>
#include "../server.h"

GN_API
gnPort gnServer_getPort(
    const gnServer *server
)
{
    if (!server)
        return 0;
    return ntohs(server->addr.sin_port);
}
