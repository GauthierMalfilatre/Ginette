#include "gnet/callback/callback.h"
#include "gnet/connection/connection.h"
#include "gnet/macros/errdef.h"
#include <stdio.h>
#include "../../include/chat_server.h"

// NOTE: This callback is called each time the server receive data from a connection (messages ...)
int chat_cb_on_receive(
    gnConnection * connection,
    const void * data,
    size_t size
)
{
    // Get user from connection to have its name 
    struct User * user = gnConnection_getUserPtr(connection);

    printf(
        "[%zu](%.*s): %.*s\n",
        gnConnection_getId(connection),  // Get ID of connection
        MAX_NAME,
        user->name,
        (int)size,
        (const char*)data
    );

    // NOTE: Pushing data into ring buffer to send later to other users
    gnRBuff_push(user->buff, data, size);

    return GNEVTOK;  // Everything is OK
}
