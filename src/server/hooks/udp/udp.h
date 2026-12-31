/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Server struct definition
*/
#ifndef KRONKNET_SERVER_UDP_H
    #define KRONKNET_SERVER_UDP_H
    #include "gnet/callback/callback.h"

int gnServer_udpPolloutHook(gnServer* server, gnConnection *conn);
int gnServer_udpPollinHook(gnServer* server, gnConnection *conn);
void gnServer_udpCleanupHook(gnServer* server);
void gnServer_udpDestroyHook(gnServer* server);

#endif /* KRONKNET_SERVER_UDP_H */
