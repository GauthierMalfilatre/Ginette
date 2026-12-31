/*
** FREE PROJECT, 2026
** GNET
** File description:
** et client data
*/
#include "gnet/callback/callback.h"
#include "gnet/client/client.h"
#include "../client.h"

GN_API
void gnClient_setUserPtr(
    gnClient *client,
    void *user_ptr
)
{
    if (!client) {
        return;
    }
    client->user_ptr = user_ptr;
}
