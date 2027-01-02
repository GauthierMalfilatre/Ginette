#include "../include/chat_client.h"
#include <stdio.h>
#include <unistd.h>

int chat_iterate_once(
    gnClient * client
)
{
    char   line[MAX_READ] = {};
    size_t len = 0;

    printf("> ");
    fflush(stdout);

    len = read(0, line, MAX_READ);

    if (len > 0) {
        gnClient_sendServer(client, line, len);
    }

    return 0;
}
