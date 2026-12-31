/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Server struct definition
*/
#ifndef KRONKNET_SERVER_TCP_H
    #define KRONKNET_SERVER_TCP_H
    #include "gnet/callback/callback.h"

int gnServer_tcpPolloutHook(gnServer* server, gnConnection *conn);
int gnServer_tcpPollinHook(gnServer* server, gnConnection *conn);
void gnServer_tcpCleanupHook(gnServer* server);

#endif /* KRONKNET_SERVER_TCP_H */
