/*
** FREE PROJECT, 2026
** GNET
** File description:
** Send message to a connection
*/
#include "connection.h"
#include "gnet/macros/errdef.h"
#include "gnet/utils/rbuff/rbuff.h"
#include <asm-generic/errno-base.h>
#include <asm-generic/errno.h>
#include <errno.h>
#include <stddef.h>
#include <stdlib.h>
#include <sys/poll.h>
#include <sys/socket.h>
#include <sys/types.h>

GN_API
int gnConnection_send(
    gnConnection *conn,
    const void *data,
    size_t size
)
{
    if (!conn || !data || size == 0) {
        return GNEVTARGS;
    }
    if (conn->sendHook) {
        return conn->sendHook(conn, data, size);
    }
    return GNEVTOK;
}
