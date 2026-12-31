/*
** FREE PROJECT, 2026
** GNET
** File description:
** Destroy a connection
*/
#include "../connection.h"
#include "gnet/connection/connection.h"
#include <stdlib.h>

GN_API
void *gnConnection_getUserPtr(
    const gnConnection *conn
)
{
    if (!conn) {
        return NULL;
    }
    return conn->user_ptr;
}
