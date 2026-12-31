/*
** FREE PROJECT, 2026
** GNET
** File description:
** Create gnMap
*/
#include "gnet/macros/optimization.h"
#include "gnet/utils/hashmap/hashmap.h"
#include <stddef.h>
#include <stdlib.h>
#include "hashmap.h"

GN_API
gnMap* gnMap_create(
    gnMapHash hashFunc,
    size_t length
)
{
    gnMap *map = NULL;

    if (length < 1) {
        return NULL;
    }
    map = calloc(1, sizeof(gnMap));
    if (!map) {
        return NULL;
    }
    map->hash = hashFunc;
    map->size = length;
    map->raw = calloc(map->size, sizeof(gnMapNode *));
    if (!map->raw) {
        free(map);
        return NULL;
    }
    return map;
}
