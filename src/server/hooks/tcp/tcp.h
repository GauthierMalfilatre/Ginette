/*
** FREE PROJECT, 2026
** GNET
** File description:
** Server struct definition
*/
#ifndef GNET_SERVER_TCP_H
    #define GNET_SERVER_TCP_H
    #include "gnet/callback/callback.h"

int gnServer_tcpPolloutHook(gnServer* server, gnConnection *conn);
int gnServer_tcpPollinHook(gnServer* server, gnConnection *conn);
void gnServer_tcpCleanupHook(gnServer* server);

#endif /* GNET_SERVER_TCP_H */
