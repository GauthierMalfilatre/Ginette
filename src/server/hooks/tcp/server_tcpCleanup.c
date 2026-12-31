/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Server tcp cleanup hook
*/
#include "../../server.h"
#include "../../../connection/connection.h"
#include "gnet/callback/callback.h"
#include "gnet/connection/connection.h"
#include "gnet/utils/monotonic.h"

void gnServer_tcpCleanupHook(
    gnServer* server
)
{
    for (int i = (int)server->pool.count - 1; i >= 1; --i) {
        if (server->pool.conns[i] && (server->pool.conns[i]->disconnected || (server->connection_timeout > 0 &&
            (monotonic() - server->pool.conns[i]->last_data) > server->connection_timeout))) {
            gnWarn(server->logger, "Kicking connection <%zu>, reason: inactivity", gnConnection_getId(server->pool.conns[i]));
            gnServer_kickAtIndex(server, i);
        }
    }
}
