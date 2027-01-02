#pragma once

#include "gnet/client/client.h"

#define MAX_NAME 10
#define MAX_READ 1024

int chat_cb_on_connect(gnClient * client);
int chat_cb_on_receive(gnClient * client, const void * data, size_t size);
int chat_cb_on_disconnect(gnClient * client);
int chat_cb_on_write(gnClient * client);

int chat_iterate_once(gnClient * client);
