/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Set a connection data
*/
#include "../connection.h"
#include "gnet/connection/connection.h"

KN_API
void gnConnection_setUserPtr(
    gnConnection *conn,
    void *user_ptr
)
{
    if (!conn) {
        return;
    }
    conn->user_ptr = user_ptr;
}
