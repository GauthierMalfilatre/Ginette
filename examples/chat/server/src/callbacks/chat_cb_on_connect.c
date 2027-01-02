#include "gnet/callback/callback.h"
#include "gnet/connection/connection.h"
#include "gnet/macros/errdef.h"
#include <stdio.h>

int chat_cb_on_connect(
    __attribute__((unused)) gnServer     * server,
    gnConnection * connection
)
{
    printf(
        "[%zu]! Connected from %s:%d\n",
        gnConnection_getId(connection),
        gnConnection_getIp(connection),
        gnConnection_getPort(connection)
    );

    return GNEVTOK;
}
