/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Destroy hashmap
*/
#include "gnet/macros/optimization.h"
#include "gnet/utils/hashmap/hashmap.h"
#include <stddef.h>
#include <stdlib.h>
#include "hashmap.h"

static void __gnMap_destroyBucket(
    gnMapNode* node
)
{
    if (!node) {
        return;
    }
    if (node->next) {
        __gnMap_destroyBucket(node->next);
    }
    if (node->deleter) {
        node->deleter(node->data);
    }
    free(node);
}

KN_API
void gnMap_destroy(
    gnMap *map
)
{
    if (!map) {
        return;
    }
    for (size_t i = 0; i < map->size; ++i) {
        __gnMap_destroyBucket(map->raw[i]);
    }
    free(map->raw);
    free(map);
}
