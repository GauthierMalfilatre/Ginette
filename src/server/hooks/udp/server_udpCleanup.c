/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Server udp cleanup hook
*/
#include "../../server.h"
#include "gnet/callback/callback.h"
#include "gnet/utils/hashmap/hashmap.h"
#include <stdint.h>
#include <sys/types.h>
#include "../../../connection/connection.h"
#include "gnet/utils/monotonic.h"

static void __check_timestamp(
    uint64_t key,
    void* value,
    void* arg
)
{
    gnServer *s = (gnServer*)arg;
    gnConnection *conn = (gnConnection *)value;

    if (monotonic() - conn->last_data > (timestamp)s->connection_timeout) {
        if (s->onDisconnect) {
            s->onDisconnect(s, conn);
        }
        gnMap_delete(s->on_udp.connections, key);
        gnConnection_destroy(conn);
    }
}

void gnServer_udpCleanupHook(
    gnServer* server
)
{
    gnMap_foreach(server->on_udp.connections, &__check_timestamp, (void *)server);
}
