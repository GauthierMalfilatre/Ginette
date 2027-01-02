#include "gnet/server/server.h"
#include "gnet/connection/connection.h"
#include "gnet/macros/errdef.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../include/chat_server.h"

// NOTE: This callback is called each time a new connection is etablished with the server
int chat_cb_on_connect(
    gnServer * server,
    gnConnection * connection
)
{
    struct AppContext * ctx = (struct AppContext*)gnServer_getUserPtr(server);

    if (ctx->nusers == MAX_USER) {
        return GNEVTKICK;  // Not enough place
    }

    printf(
        "[%zu]! Connected from %s:%d\n",
        gnConnection_getId(connection),  // Get ID of connection (assigned by ginette)
        gnConnection_getIp(connection),  // Get IP address of connection
        gnConnection_getPort(connection) // Get port used by connection
    );

    ctx->users[ctx->nusers] = malloc(sizeof(struct User));
    ctx->users[ctx->nusers]->connection = connection;
    ctx->users[ctx->nusers]->buff = gnRBuff_create(1024);
    snprintf(ctx->users[ctx->nusers]->name, MAX_NAME, "Anonymous#%05zu", gnConnection_getId(connection));
    // NOTE: Setting the user as userPtr for this connection, so we can get it later
    gnConnection_setUserPtr(connection, ctx->users[ctx->nusers]);
    ++ctx->nusers;

    return GNEVTOK;  // Everything is OK
}
