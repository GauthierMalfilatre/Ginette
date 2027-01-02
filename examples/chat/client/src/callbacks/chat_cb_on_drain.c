#include <gnet/client/client.h>
#include <gnet/macros/errdef.h>
#include <stdio.h>

int chat_cb_on_write(
    __attribute__((unused)) gnClient * client
)
{
    printf("[!] Drained!\n");

    return GNEVTOK;
}
