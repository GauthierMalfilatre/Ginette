#include "gnet/callback/callback.h"
#include "gnet/connection/connection.h"
#include "gnet/macros/errdef.h"
#include <stdio.h>

// NOTE: This callback is called each time a new connection is etablished with the server
int chat_cb_on_connect(
    __attribute__((unused)) gnServer * server,
    gnConnection * connection
)
{
    printf(
        "[%zu]! Connected from %s:%d\n",
        gnConnection_getId(connection),  // Get ID of connection (assigned by ginette)
        gnConnection_getIp(connection),  // Get IP address of connection
        gnConnection_getPort(connection) // Get port used by connection
    );

    return GNEVTOK;  // Everything is OK
}
