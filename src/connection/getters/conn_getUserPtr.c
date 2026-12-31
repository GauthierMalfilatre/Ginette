/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Destroy a connection
*/
#include "../connection.h"
#include "gnet/connection/connection.h"
#include <stdlib.h>

KN_API
void *gnConnection_getUserPtr(
    const gnConnection *conn
)
{
    if (!conn) {
        return NULL;
    }
    return conn->user_ptr;
}
