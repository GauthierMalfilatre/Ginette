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

// NOTE: 104b -> 96b thanks to structure padding
///////////////////////////////////////////////////////////////////////////////
/**
 * @struct  connection_s
 *
 * @brief   Connection structure, store informations for the server and a
 *          generic ptr to connection information (given by user)
 */
///////////////////////////////////////////////////////////////////////////////
typedef struct gnet_connection_s {

    char                  ip[INET_ADDRSTRLEN]; //!< The well-formated ip adrr
    struct sockaddr_in    addr;                //!< The actual addr

    gnConnection_sendHook sendHook;            //!< The send hook
    void                 *user_ptr;            //!< The user datas (eg User struct ...)
    gnRBuff              *out_buff;            //!< The out buffer    
    size_t                id;                  //!< The id of the connection ( !same as fd )
    uint64_t              last_data;           //!< The last time (ms)

    gnSocket              fd;                  //!< The fd of the client (or the server in UDP mode)
    gnFlags               flags;               //!< The flags
    socklen_t             addr_length;         //!< The length of the addr
    int                   epollfd;             //!< The epoll fd of the server pool

    gnPort                port;                //!< The port using by the connection
    gnBool                disconnected;        //!< Is disconnected ?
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
