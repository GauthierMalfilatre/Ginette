#include "gnet/client/client.h"
#include "gnet/callback/callback.h"
#include "gnet/macros/errdef.h"
#include "gnet/macros/types.h"
#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int onConnectionCallback([[maybe_unused]] gnClient *client)
{
    printf("Connected !!\n");
    return GNEVTOK;
}

int onReadCallback([[maybe_unused]] gnClient *client, [[maybe_unused]] const void *data, [[maybe_unused]] size_t size)
{
    printf("%.*s\n", (int)size, (char *)data);
    fflush(stdout);
    return GNEVTOK;
}

int onDisconnectionCallback([[maybe_unused]] gnClient *client)
{
    printf("\nExiting !!\n");
    return GNEVTOK;
}

void set_stdin_nonblocking(void)
{
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
}

int main(void)
{
    gnClient *client = gnClient_create(gnTCP);

    if (!client)
        return 84;

    gnClient_setLogLevel(client, gnLogTrace);
    gnClient_setLogOutput(client, stdout);
    gnClient_setOnConnect(client, &onConnectionCallback);
    gnClient_setOnRead(client, &onReadCallback);
    gnClient_setOnDisconnect(client, &onDisconnectionCallback);

    if (gnClient_connect(client, "localhost", 4242) != GNEVTOK) {
        gnClient_destroy(client);
        return 84;
    }

    set_stdin_nonblocking();

    char kbd_buffer[512];

    while (gnClient_isRunning(client)) {
        
        gnClient_runOnce(client, 10);
        memset(kbd_buffer, 0, sizeof(kbd_buffer));
        ssize_t n = read(STDIN_FILENO, kbd_buffer, sizeof(kbd_buffer) - 2);
        if (n > 0) {
            if (kbd_buffer[n - 1] == '\n') {
                kbd_buffer[n - 1] = '\r';
                kbd_buffer[n] = '\n';
                n += 1;
            }
            gnClient_sendServer(client, kbd_buffer, n);
        }
    }
    
    gnClient_destroy(client);
    return 0;
}
