/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Header file for KRONKNET, a simple ring-buffer library in C.
*/
#ifndef KRONKNET_HASHMAP_IMPL_H
    #define KRONKNET_HASHMAP_IMPL_H
    #include "gnet/utils/hashmap/hashmap.h"
    #include <stddef.h>
    #include <stdint.h>

typedef struct gnet_hashmap_node_s {

    uint64_t                        key;        //!< The unhashed key (ip << 32 | port)
    uint64_t                        hash;       //!< The hash (to overwring)
    void*                           data;       //!< The connection data ptr
    struct gnet_hashmap_node_s* next;       //!< The next node
    struct gnet_hashmap_node_s* prev;       //!< The previous node
    gnMapDeleter                    deleter;    //!< How to clear this data

} gnMapNode;

// NOTE: Using for UDP mode in gnet
typedef struct gnet_hashmap_s {

    size_t      inserted;  //!< The nbr of insterted data
    size_t      size;      //!< The size of the hashmap
    gnMapNode** raw;       //!< The raw array of nodes
    gnMapHash   hash;      //!< The hash function

} gnMap;

int gnMap_reHash(gnMap* map, size_t newSize);

#endif /* KRONKNET_HASHMAP_IMPL_H */
