#include "gnet/server/server.h"
#include "gnet/utils/rbuff/rbuff.h"
#include "gnet/connection/connection.h"
#include "../include/chat_server.h"

int chat_iterate_once(struct AppContext * ctx, gnServer * server __attribute__((unused)))
{
    const char bff[1024] = {};

    for (size_t i = 0; i < ctx->nusers; ++i) {
        // NOTE: Is the ring buffer is not empty we send message
        if (!gnRBuff_isEmpty(ctx->users[i]->buff)) {

            // NOTE: Peeking datas from ring buffer to our buffer
            ssize_t peeked = gnRBuff_peek(ctx->users[i]->buff, (uint8_t *)bff, gnRBuff_usage(ctx->users[i]->buff));

            // NOTE: Poping peeked data, to NULL cause they're already peecked
            gnRBuff_pop(ctx->users[i]->buff, NULL , peeked);

            for (size_t j = 0; j < ctx->nusers; ++j) {
                if (j == i) continue;
                // NOTE: Sending the name of the user who sent the message
                gnConnection_send(ctx->users[j]->connection, ctx->users[i]->name, MAX_NAME);
                gnConnection_send(ctx->users[j]->connection, ": ", 2);

                // NOTE: Sending the content of message (in bff)
                gnConnection_send(ctx->users[j]->connection, bff, peeked);
            }
        }
    }
    return 0;
}
