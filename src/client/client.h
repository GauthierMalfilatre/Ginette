/*
** FREE PROJECT, 2026
** GNET
** File description:
** Client struct private impl
*/
#ifndef GNET_CLIENT_IMPL_H
    #define GNET_CLIENT_IMPL_H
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

    struct sockaddr_in      addr;          //!< The address of the client
    gnLoggerData            logger;        //!< The logger context

    gnClient_OnConnect_t    onConnection;  //!< The callback when the client is connected
    gnClient_OnRead_t       onRead;        //!< The callback when the client receive data
    gnClient_OnWrite_t      onWrite;       //!< The callback when the client has drained his internal buffer
    gnClient_OnDisconnect_t onDisconnect;  //!< The callback when the client disconnect
    void*                   user_ptr;      //!< The user data ?
    gnRBuff*                buff;          //!< The out buffer (when send is not possible)

    gnFlags                 flags;         //!< The flags of the client
    gnSocket                fd;            //!< The file descriptor of the client
    short                   events;        //!< The events
    gnBool                  running;       //!< Is the client running ??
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

#endif /* GNET_CLIENT_IMPL_H */
