/*
** FREE PROJECT, 2026
** GNET
** File description:
** Server struct definition
*/
#ifndef GNET_CONNECTION_TCP_H
    #define GNET_CONNECTION_TCP_H
    #include "../../connection.h"

int gnConnection_tcpSendHook(gnConnection *conn, const void *data, size_t size);

#endif /* GNET_CONNECTION_TCP_H */
