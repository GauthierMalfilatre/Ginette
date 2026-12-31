/*
** FREE PROJECT, 2026
** GNET
** File description:
** Get id of a connection
*/
#include "gnet/connection/connection.h"
#include <stddef.h>
#include "../connection.h"

GN_API
size_t gnConnection_getId(
    const gnConnection *conn
)
{
    if (!conn) {
        return -1UL;
    }
    return conn->id;
}
