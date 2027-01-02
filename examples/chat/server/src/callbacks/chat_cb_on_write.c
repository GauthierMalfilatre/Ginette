#include "gnet/connection/connection.h"
#include <gnet/macros/errdef.h>
#include <stdio.h>

// NOTE: This callback is called each time the buffer of a connection is fully drained:
// NOTE: To send a message to a connection, a non-blocking "send()" syscall is done.
// NOTE: If there is remaining data after the send, Ginette will push it into a dedicated buffer,
// NOTE: Owned by the connection. Then, if this buffer isn't empty, every iteration of server loop
// NOTE: will try to empty it by retrying to send the data. This is what I call "draining".
// NOTE: So this vvvvv callback will be called when the buffer of the connection is empty,
// NOTE: after it was non empty. This callback shouldn't be called that much, but you may want to
// NOTE: update a state or idk what.
int chat_cb_on_write(
    gnConnection * connection
)
{
    printf(
        "[%zu]! Fully drained\n",
        gnConnection_getId(connection)  // Get ID of connection
    );

    return GNEVTOK;  // Everything is awesome
}
