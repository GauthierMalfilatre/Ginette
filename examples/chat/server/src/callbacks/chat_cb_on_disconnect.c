#include "gnet/callback/callback.h"
#include "gnet/connection/connection.h"
#include "gnet/macros/errdef.h"
#include <stdio.h>

int chat_cb_on_disconnect(
    __attribute__((unused)) gnServer     * server,
    gnConnection * connection
)
{
    printf(
        "[%zu]! Connection closed\n",
        gnConnection_getId(connection)
    );

    return GNEVTOK;
}
