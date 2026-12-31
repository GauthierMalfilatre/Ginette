/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Client struct private impl
*/
#ifndef KRONKNET_CLIENT_IMPL_H
    #define KRONKNET_CLIENT_IMPL_H
    #include "gnet/callback/callback.h"
    #include "gnet/macros/types.h"
    #include "gnet/utils/rbuff/rbuff.h"
    #include <netinet/in.h>
    #include "../utils/logger/logger.h"

///////////////////////////////////////////////////////////////////////////////
/**
 * @struct gnet_client_s
 *
 * @brief  Client structure, containing necessary data to the client: fd, data
 */
///////////////////////////////////////////////////////////////////////////////
typedef struct gnet_client_s {

    gnFlags                 flags;         //!< The flags of the client
    gnBool                  running;       //!< Is the client running ??
    gnSocket                fd;            //!< The file descriptor of the client
    void*                   user_ptr;      //!< The user data ?
    gnRBuff*                buff;          //!< The out buffer (when send is not possible)
    short                   events;        //!< The events
    struct sockaddr_in      addr;          //!< The address of the client
    gnClient_OnConnect_t    onConnection;  //!< The callback when the client is connected
    gnClient_OnRead_t       onRead;        //!< The callback when the client receive data
    gnClient_OnWrite_t      onWrite;       //!< The callback when the client has drained his internal buffer
    gnClient_OnDisconnect_t onDisconnect;  //!< The callback when the client disconnect
    gnLoggerData            logger;        //!< The logger context
    union {
        struct {} on_tcp;
        struct {} on_udp;
    };

} gnClient;
///////////////////////////////////////////////////////////////////////////////

int gnClient_receiveData(gnClient *client);


///////////////////////////////////////////////////////////////////////////////
/**
 * @brief Initialize a client instance.
 *
 * @param client The client to initialize.
 * @return 0 on success, -1 on failure.
 */
///////////////////////////////////////////////////////////////////////////////
int gnClient_init(gnClient *client, gnFlags flags);
///////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////
/**
 * @brief Release the internal resources owned by a client.
 *
 * @param client The client to clear.
 */
///////////////////////////////////////////////////////////////////////////////
void gnClient_clear(gnClient *client);
///////////////////////////////////////////////////////////////////////////////

#endif /* KRONKNET_CLIENT_IMPL_H */
