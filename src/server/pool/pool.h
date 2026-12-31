/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Pool of epoll watched fds struct definition
*/
#ifndef KRONKNET_POOL_H
    #define KRONKNET_POOL_H
    #include <stddef.h>
    #include <stdint.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <stdbool.h>

typedef struct gnet_connection_s gnConnection;

///////////////////////////////////////////////////////////////////////////////
/**
 * @struct  gnongnet_pool_s
 *
 * @brief   epoll pool struct, with the connections, size and capacity
 *
 * @note    The server socket is registered with a NULL connection
 *          (epoll_event.data.ptr == NULL)
 */
///////////////////////////////////////////////////////////////////////////////
typedef struct gnet_pool_s {

    int            epollfd;  //!< The fd of epoll
    gnConnection **conns;    //!< The connections
    size_t         size;     //!< The capacity of the pool
    size_t         count;    //!< The number of fds in the pool

} gnPool;
///////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////
/**
 * @brief         Register [fd] insinde [pool], whith [events] events.
 *
 * @param pool    The pool in which [fd] will be register
 * @param fd      The file descriptor to register
 * @param conn    The connection of [fd] (NULL for the server)
 * @param events  The epoll events of [fd]
 * @return        0 on success, -1 otherwise
 */
///////////////////////////////////////////////////////////////////////////////
int gnPool_registerFd(gnPool *pool, int fd, gnConnection *conn, uint32_t events);
///////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////
/**
 * @brief         Modify the watched events of [fd] inside [pool]
 *
 * @param pool    The pool in which [fd] is registered
 * @param fd      The file descriptor to modify
 * @param conn    The connection of [fd] (NULL for the server)
 * @param events  The new epoll events of [fd]
 * @return        0 on success, -1 otherwise
 */
///////////////////////////////////////////////////////////////////////////////
int gnPool_modifyFd(gnPool *pool, int fd, gnConnection *conn, uint32_t events);
///////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////
/**
 * @brief         Unregister [fd] from [pool]
 *
 * @param pool    The pool from which [fd] will be unregister
 * @param fd      The file descriptor to unregister
 * @return        0 on success, -1 otherwise
 */
///////////////////////////////////////////////////////////////////////////////
int gnPool_unregister(gnPool *pool, int fd);
///////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////
/**
 * @brief         Unregister the fd at [index] from [pool]
 *
 * @param pool    The pool from which fd at [index] will be unregister
 * @param index   The index of the file descriptor to unregister
 * @return        0 on success, -1 otherwise
 */
///////////////////////////////////////////////////////////////////////////////
int gnPool_unregisterAtIndex(gnPool *pool, size_t index);
///////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////
/**
 * @brief         Init the pool
 *
 * @param pool    The pool to init
 * @return        0 on success, -1 otherwise
 */
///////////////////////////////////////////////////////////////////////////////
int gnPool_init(gnPool *pool);
///////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////
/**
 * @brief         Clear the pool
 *
 * @param pool    The pool to clear
 * @return        Returns nothing
 */
///////////////////////////////////////////////////////////////////////////////
void gnPool_clear(gnPool *pool);
///////////////////////////////////////////////////////////////////////////////

#endif /* KRONKNET_POOL_H */
