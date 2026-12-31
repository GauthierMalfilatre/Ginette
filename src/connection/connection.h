/*
** FREE PROJECT, 2026
** GNET
** File description:
** Connection struct definition
*/
#ifndef GNET_CONNECTION_IMPL_H
    #define GNET_CONNECTION_IMPL_H
    #include "gnet/callback/callback.h"
    #include "gnet/macros/types.h"
    #include "gnet/utils/rbuff/rbuff.h"
    #include <stdbool.h>
    #include <stddef.h>
    #include <netinet/in.h>
    #include <stdint.h>
    #include <sys/socket.h>

typedef int (*gnConnection_sendHook)(gnConnection *, const void *, size_t);

///////////////////////////////////////////////////////////////////////////////
/**
 * @struct  connection_s
 *
 * @brief   Connection structure, store informations for the server and a
 *          generic ptr to connection information (given by user)
 */
///////////////////////////////////////////////////////////////////////////////
typedef struct gnet_connection_s {

    gnBool                disconnected;        //!< Is disconnected ?
    gnSocket              fd;                  //!< The fd of the client (or the server in UDP mode)
    gnFlags               flags;               //!< The flags
    size_t                id;                  //!< The id of the connection ( !same as fd )
    socklen_t             addr_length;         //!< The length of the addr
    struct sockaddr_in    addr;                //!< The actual addr
    gnPort                port;                //!< The port using by the connection
    char                  ip[INET_ADDRSTRLEN]; //!< The well-formated ip adrr
    uint64_t              last_data;           //!< The last time (ms)
    void                 *user_ptr;            //!< The user datas (eg User struct ...)
    gnRBuff              *out_buff;            //!< The out buffer    
    gnConnection_sendHook sendHook;            //!< The send hook
    int                   epollfd;             //!< The epoll fd of the server pool
    union {
        struct {} on_udp;  //!< On UDP datas
        struct {} on_tcp;  //!< On tcp datas
    };

} gnConnection;
///////////////////////////////////////////////////////////////////////////////

// TODO: Documentation
gnConnection *gnConnection_accept(const gnServer *server);
void gnConnection_destroy(gnConnection *conn);

gnConnection *gnConnection_create(const struct sockaddr_in* addr, gnFlags flags);

int gnConnection_setEvents(gnConnection *conn, uint32_t events);

#endif /* GNET_CONNECTION_IMPL_H */
