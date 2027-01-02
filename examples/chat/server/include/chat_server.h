#pragma once
#include "gnet/callback/callback.h" 
#include "gnet/utils/rbuff/rbuff.h"

#define MAX_NAME 16
#define MAX_USER  4

// NOTE: A client
struct User
{
    char name[MAX_NAME];
    gnConnection * connection;
    gnRBuff      * buff; //!< To store messages
};

// NOTE: App context
struct AppContext
{
    struct User * users[MAX_USER];
    gnServer    * server;
    size_t        nusers;
};

// NOTE: Callbacks
int chat_cb_on_connect(gnServer * server, gnConnection * connection);
int chat_cb_on_receive(gnConnection * connection, const void * data, size_t size);
int chat_cb_on_disconnect(gnServer * server, gnConnection * connection);
int chat_cb_on_write(gnConnection * connection);

// NOTE: Just for clean main loop
int chat_iterate_once(struct AppContext * ctx, gnServer * server);
