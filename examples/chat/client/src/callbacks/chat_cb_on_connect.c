#include "../../include/chat_client.h"
#include "gnet/macros/errdef.h"
#include <gnet/client/client.h>
#include <stdio.h>
#include <unistd.h>

int chat_cb_on_connect(
    __attribute__((unused)) gnClient * client
)
{
    char input[MAX_NAME];
    size_t ilen;

    printf("[!] Connected\n");

    printf("[!] Your name? ");
    fflush(stdout);

    ilen = read(0, input, MAX_NAME);

    gnClient_sendServer(client, "NAME", 4);
    gnClient_sendServer(client, input, ilen);

    printf("[!] Hello %.*s!\n", (int)ilen, input);

    return GNEVTOK;
}
