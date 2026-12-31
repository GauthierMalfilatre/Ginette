/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Delete data into gnMap
*/
#include "gnet/macros/optimization.h"
#include "gnet/utils/hashmap/hashmap.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/types.h>
#include "hashmap.h"

static void __gnMapNode_delete(
    gnMapNode** bucket,
    gnMapNode* node
)
{
    if (!node->prev) {
        *bucket = node->next;
    } else {
        node->prev->next = node->next;
    }
    if (node->next) {
        node->next->prev = node->prev;
    }
    free(node);
}

KN_API
int gnMap_delete(
    gnMap *map,
    uint64_t key
)
{
    uint64_t hashed;
    uint64_t idx;

    if (!map || map->size == 0 || !map->hash) {
        return -1;
    }
    hashed = map->hash(key);
    idx = hashed % map->size;
    for (gnMapNode* tmp = map->raw[idx]; tmp; tmp = tmp->next) {
        if (tmp->key == key) {
            __gnMapNode_delete(&map->raw[idx], tmp);
            return 0;
        }
    }
    return -1;
}
