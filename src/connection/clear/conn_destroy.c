/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Destroy a connection
*/
#include "../connection.h"
#include "gnet/connection/connection.h"
#include "gnet/macros/types.h"
#include "gnet/utils/rbuff/rbuff.h"
#include <stdlib.h>
#include <unistd.h>

void gnConnection_destroy(
    gnConnection *conn
)
{
    if (!conn) {
        return;
    }
    if ((conn->flags & gnTCP) && conn->fd != -1) {
        close(conn->fd);
        conn->fd = -1;
    }
    if (conn->out_buff) {
        gnRBuff_destroy(conn->out_buff);
    }
    free(conn);
}
