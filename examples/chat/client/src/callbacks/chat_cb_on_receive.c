#include "../../include/chat_client.h"
#include <gnet/callback/callback.h>
#include <gnet/macros/errdef.h>

int chat_cb_on_receive(
    __attribute__((unused)) gnClient * client,
    const void * data,
    size_t size
)
{
    printf("%.*s", (int)size, (char*)data);
    fflush(stdout);

    return GNEVTOK;
}
