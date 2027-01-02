#include <stdio.h>
#include "gnet/client/client.h"
#include "../include/chat_client.h"

int main(
    __attribute__((unused)) int argc,
    __attribute__((unused)) char *const *argv
)
{
    printf("Hello from client of chat example\n");

    // NOTE: Creating a client in TCP mode
    gnClient * client = gnClient_create(gnTCP);

    gnClient_setOnConnect(client, chat_cb_on_connect);
    gnClient_setOnRead(client, chat_cb_on_receive);
    gnClient_setOnDisconnect(client, chat_cb_on_disconnect);
    gnClient_setOnWrite(client, chat_cb_on_write);

    gnClient_connect(client, "localhost", 4242);

    // NOTE: Running the client
    while (gnClient_isRunning(client)) {
        gnClient_runOnce(client, 25);
        chat_iterate_once(client);
    }

    // NOTE: Destroying the client to free data
    gnClient_destroy(client);
    return 0;
}
