#include "../../include/chat_client.h"
#include <gnet/client/client.h>
#include <gnet/macros/errdef.h>
#include <stdio.h>

int chat_cb_on_disconnect(
    __attribute__((unused)) gnClient * client
)
{
    printf("[!] Disconnected!\n");

    return GNEVTOK;
}
