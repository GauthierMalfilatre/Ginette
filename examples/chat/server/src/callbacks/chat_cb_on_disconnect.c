#include "gnet/callback/callback.h"
#include "gnet/connection/connection.h"
#include "gnet/macros/errdef.h"
#include <stdio.h>
#include <stdlib.h>
#include "../../include/chat_server.h"

// NOTE: This callback is called each time a connection is lost (disconnectiong, idling (->udp), ...)
int chat_cb_on_disconnect(
    __attribute__((unused)) gnServer * server,
    gnConnection * connection
)
{
    printf(
        "[%zu]! Connection closed\n",
        gnConnection_getId(connection)  // Get ID of connection
    );

    // NOTE: Thanks to userPtr set in on_connect, we can get the user from the connection
    struct User * user = gnConnection_getUserPtr(connection);
    
    gnRBuff_destroy(user->buff);
    free(user);

    return GNEVTOK;  // Everything is OKKKK
}
