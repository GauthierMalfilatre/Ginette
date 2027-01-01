/*
** FREE PROJECT, 2026
** GNET
** File description:
** Server struct definition
*/
#ifndef GNET_SERVER_IMPL_H
    #define GNET_SERVER_IMPL_H
    #include "gnet/callback/callback.h"
    #include "gnet/macros/types.h"
    #include <stdbool.h>
    #include <stddef.h>
    #include <stdint.h>
    #include "gnet/utils/hashmap/hashmap.h"
    #include "pool/pool.h"
    #include "gnet/macros/types.h"
    #include "../utils/logger/logger.h"

    #define GN_MAX_EVENTS 1024  //!< Max events returned by one epoll_wait

///////////////////////////////////////////////////////////////////////////////
/**
 * @brief Declararion of pollin hook
 *
 * @note  conn is the epoll data.ptr: NULL means the server socket.
 *        conn does not serve in UDP mode
 * @return GNEVTKICK if conn has been kicked (and destroyed)
 */
///////////////////////////////////////////////////////////////////////////////
typedef int (*gnServer_onPollinHook)(gnServer *server, gnConnection *conn);
///////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////
/**
 * @brief Declaration of pollout hook
 *
 * @note  conn does not serve in UDP mode
 */
///////////////////////////////////////////////////////////////////////////////
typedef int (*gnServer_onPolloutHook)(gnServer *server, gnConnection *conn);
///////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////
/**
 * @brief Declaration of Cleanup hook (clear inactive connections)
 */
///////////////////////////////////////////////////////////////////////////////
typedef void (*gnServer_onCleanupHook)(gnServer *server);
///////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////
/**
 * @brief Declaration of Destruction hook
 */
///////////////////////////////////////////////////////////////////////////////
typedef void (*gnServer_onDestructionHook)(gnServer *server);
///////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////
/**
 * @struct  server_s
 *
 * @brief   Server structure, containing necessary datas: epoll pool, addr, ...
 */
///////////////////////////////////////////////////////////////////////////////
typedef struct gnet_server_s {

    gnPool                     pool;                 //!< The epoll pool of fds to look on

    gnLoggerData               logger;               //!< The logger data
    char                       ip[INET_ADDRSTRLEN];  //!< The ip as a string
    struct sockaddr_in         addr;                 //!< The address of the server

    void*                      user_ptr;             //!< Data like a struct given by the user
    uint64_t                   connection_timeout;   //!< The max seconds the connections can rest withoud sending data (default: UDP = 30,000, TCP = 180,000)
    gnServer_OnConnect_t       onConnection;         //!< onConnection callback
    gnServer_OnRead_t          onRead;               //!< onRead callback
    gnServer_OnWrite_t         onWrite;              //!< onWrite callback
    gnServer_OnDisconnect_t    onDisconnect;         //!< onDisconnect callback
    gnServer_onPollinHook      onPollinHook;         //!< on pollin hook
    gnServer_onPolloutHook     onPolloutHook;        //!< on pollout hook
    gnServer_onCleanupHook     onCleanupHook;        //!< on cleanup hook
    gnServer_onDestructionHook onDestroyHook;        //!< on destruction hook

    union {
        struct {} on_tcp;  //!< Specific on TCP (maybe later were gonna add smth)
        struct {

            gnMap* connections;  //!< The hashmap that contains gnConnections

        } on_udp;  //!< Specific on UDP
        
    };  //!< The union to switch between protocols

    gnSocket                   fd;                   //!< The fd of the server socket
    gnFlags                    flags;                //!< The flags given at creation
    gnBool                     running;              //!< Is the server running

} gnServer;
///////////////////////////////////////////////////////////////////////////////


// TODO: Documentation

// NOTE: ON TCP
void gnServer_kick(gnServer *server, gnConnection *conn);
void gnServer_kickAtIndex(gnServer *server, size_t idx);

int gnServer_onPollinUDP(gnServer *server);

///////////////////////////////////////////////////////////////////////////////
/**
 * @brief Initialize an existing server instance.
 *
 * @param server The server to initialize.
 * @param port   The port to bind to.
 * @param flags  The flags to apply.
 * @return 0 on success, -1 on failure.
 */
///////////////////////////////////////////////////////////////////////////////
int gnServer_init(gnServer *server, gnPort port, gnFlags flags);
///////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////
/**
 * @brief Release the internal resources owned by a server.
 *
 * @param server The server to clear.
 */
///////////////////////////////////////////////////////////////////////////////
void gnServer_clear(gnServer *server);
///////////////////////////////////////////////////////////////////////////////

#endif /* GNET_SERVER_IMPL_H */
