/*
** FREE PROJECT, 2026
** GNET
** File description:
** Disconnect a client
*/
#include "gnet/callback/callback.h"
#include "gnet/connection/connection.h"
#include <stdbool.h>
#include <stddef.h>
#include "../connection.h"

GN_API
void gnConnection_disconnect(
    gnConnection *conn
)
{
    if (!conn) {
        return;
    }
    conn->disconnected = true;
}
