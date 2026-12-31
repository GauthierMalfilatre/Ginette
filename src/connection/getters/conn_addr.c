/*
** FREE PROJECT, 2026
** GNET
** File description:
** Get the addr (ip | port) of the connection
*/
#include "../connection.h"
#include "gnet/connection/connection.h"
#include "gnet/macros/types.h"
#include <stdint.h>

GN_API
const char *gnConnection_getIp(
    const gnConnection *conn
)
{
    if (!conn) {
        return NULL;
    }
    return conn->ip;
}

GN_API
gnPort gnConnection_getPort(
    const gnConnection *conn
)
{
    if (!conn) {
        return 0;
    }
    return conn->port;
}
