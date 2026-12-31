/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Search in gnMap
*/
#include "gnet/macros/optimization.h"
#include "gnet/utils/hashmap/hashmap.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdnoreturn.h>
#include "hashmap.h"

KN_API
void* gnMap_search(
    const gnMap* map,
    uint64_t key
)
{
    uint64_t hashed;

    if (!map || map->size == 0 || !map->hash) {
        return NULL;
    }
    hashed = map->hash(key);
    for (gnMapNode* tmp = map->raw[hashed % map->size]; tmp; tmp = tmp->next) {
        if (tmp->key == key) {
            return tmp->data;
        }
    }
    return NULL;
}
