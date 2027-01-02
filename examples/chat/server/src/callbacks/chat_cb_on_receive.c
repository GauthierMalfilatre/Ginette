#include "gnet/callback/callback.h"
#include "gnet/connection/connection.h"
#include "gnet/macros/errdef.h"
#include <stdio.h>
#include <string.h>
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

    if (size > 4 && !strncmp((const char *)data, "NAME", 4)) {
        snprintf(user->name, MAX_NAME, "%.*s#%05zu", (int)((size - 4 - 1) < 10 ? (size - 4 - 1) : 10), (char *)(data + 4), gnConnection_getId(connection));
    } else {
        // NOTE: Pushing data into ring buffer to send later to other users
        gnRBuff_push(user->buff, data, size);
    }

    return GNEVTOK;  // Everything is OK
}
