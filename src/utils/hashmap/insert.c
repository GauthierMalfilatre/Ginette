/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Create gnMap
*/
#include "gnet/macros/optimization.h"
#include "gnet/utils/hashmap/hashmap.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "hashmap.h"

static int __gnMap_addNode(
    gnMapNode** bucket,
    void* value,
    uint64_t hash,
    gnMapDeleter deleter,
    uint64_t key
)
{
    gnMapNode* node = calloc(1, sizeof(gnMapNode));

    if (!node) {
        return -1;
    }
    node->data = value;
    node->deleter = deleter;
    node->hash = hash;
    node->next = *bucket;
    node->prev = NULL;
    node->key = key;
    if (node->next) {
        node->next->prev = node;
    }
    *bucket = node;
    return 0;
}

static void __gnMap_overwrite(
    gnMapNode* node,
    void* value,
    gnMapDeleter deleter
)
{
    if (node->deleter) {
        node->deleter(node->data);
    }
    node->data = value;
    node->deleter = deleter;
}

KN_API
int gnMap_insert(
    gnMap *map,
    uint64_t key,
    void *value,
    gnMapDeleter deleter
)
{
    uint64_t hashed;
    uint64_t idx;

    if (!map || !map->hash || map->size == 0) {
        return -1;
    }
    hashed = map->hash(key);
    idx = hashed % map->size;
    for (gnMapNode* tmp = map->raw[idx]; tmp; tmp = tmp->next) {
        if (tmp->key == key) {
            __gnMap_overwrite(tmp, value, deleter);
            return 0;
        }
    }
    if (((double)map->inserted / (double)map->size) > 0.75) {
        if (gnMap_reHash(map, map->size * 2) == -1) {
            return -1;
        }
    }
    if (__gnMap_addNode(&map->raw[idx], value, hashed, deleter, key) == -1) {
        return -1;
    }
    ++map->inserted;
    return 0;
}
