#include "gnet/connection/connection.h"
#include <gnet/macros/errdef.h>
#include <stdio.h>

int chat_cb_on_write(
    gnConnection * connection
)
{
    printf(
        "[%zu]! Fully drained\n",
        gnConnection_getId(connection)
    );

    return GNEVTOK;
}
