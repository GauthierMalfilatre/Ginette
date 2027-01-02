#include "gnet/callback/callback.h"
#include "gnet/connection/connection.h"
#include "gnet/macros/errdef.h"
#include <stdio.h>

int chat_cb_on_receive(
    __attribute__((unused)) gnConnection * connection,
    const void * data,
    size_t size
)
{
    printf(
        "[%zu]: %.*s\n",
        gnConnection_getId(connection),
        (int)size,
        (const char*)data
    );
    fflush(stdout);

    return GNEVTOK;
}
