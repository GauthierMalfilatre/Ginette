#include "gnet/callback/callback.h"
#include "gnet/server/server.h"
#include "gnet/connection/connection.h"
#include <stdio.h>
#include "../include/chat_server.h"

int main(
    __attribute__((unused)) int argc,
    __attribute__((unused)) char *const *argv
)
{
    printf("Hello from server of chat example\n");

    struct AppContext ctx = {0};

    // NOTE: Creating the server in TCP mode, listening on port 4242
    gnServer * server = gnServer_create(4242, gnTCP);

    ctx.server = server;

    // NOTE: Setting the output of servers logs
    gnServer_setLogOutput(server, stderr);

    // NOTE: Setting the level to log
    gnServer_setLogLevel(server, gnLogTrace);

    // NOTE: Setting the "userPtr" (eg a generic ptr the user can retreive from a "gnServer *")
    gnServer_setUserPtr(server, &ctx);

    // NOTE: Setting the callback the server will call when a new connection is etablished
    gnServer_setOnConnect(server, chat_cb_on_connect);

    // NOTE: Setting the callback the server will call when a connection close
    gnServer_setOnDisconnect(server, chat_cb_on_disconnect);

    // NOTE: Setting the callback the server will call when data is received from a connection
    gnServer_setOnRead(server, chat_cb_on_receive);

    // NOTE: Setting the callback the server will call when it finish draining on a connection
    gnServer_setOnWrite(server, chat_cb_on_write);

    // NOTE: Running the server until it stop (a server is meant to stay on "forever"...)
    while (gnServer_isRunning(server)) {
        // NOTE: You can calculate the timeout (timeout = fixed_tickrate - time_of_this_iteration (or smth like that))
        gnServer_runOnce(server, -1);
        chat_iterate_once(&ctx, server);
    }

    // NOTE: Cleaning up server. User Ptr are not free'd!
    gnServer_destroy(server);
    return 0;
}
