/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Server udp destroy hook
*/
#include "../../server.h"
#include "gnet/utils/hashmap/hashmap.h"

void gnServer_udpDestroyHook(
    gnServer* server
)
{
    gnMap_destroy(server->on_udp.connections);
}
