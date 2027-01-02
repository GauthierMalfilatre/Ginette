#include "gnet/callback/callback.h"
#include "gnet/connection/connection.h"
#include "gnet/macros/errdef.h"
#include <stdio.h>

// NOTE: This callback is called each time the server receive data from a connection (messages ...)
int chat_cb_on_receive(
    gnConnection * connection,
    const void * data,
    size_t size
)
{
    printf(
        "[%zu]: %.*s\n",
        gnConnection_getId(connection),  // Get ID of connection
        (int)size,
        (const char*)data
    );

    return GNEVTOK;  // Everything is OK
}
