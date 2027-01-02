#pragma once
#include "gnet/callback/callback.h" 

// NOTE: Callbacks
int chat_cb_on_connect(gnServer * server, gnConnection * connection);
int chat_cb_on_receive(gnConnection * connection, const void * data, size_t size);
int chat_cb_on_disconnect(gnServer * server, gnConnection * connection);
int chat_cb_on_write(gnConnection * connection);
