#include "gnet/callback/callback.h"
#include "gnet/connection/connection.h"
#include "gnet/macros/errdef.h"
#include <stdio.h>

// NOTE: This callback is called each time a connection is lost (disconnectiong, idling (->udp), ...)
int chat_cb_on_disconnect(
    __attribute__((unused)) gnServer     * server,
    gnConnection * connection
)
{
    printf(
        "[%zu]! Connection closed\n",
        gnConnection_getId(connection)  // Get ID of connection
    );

    return GNEVTOK;  // Everything is OKKKK
}
