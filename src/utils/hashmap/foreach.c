/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Foreach map
*/
#include "gnet/macros/optimization.h"
#include "gnet/utils/hashmap/hashmap.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "hashmap.h"

KN_API
void gnMap_foreach(
    const gnMap *map,
    gnMapFunction function,
    void* arg
)
{
    gnMapNode* next = NULL;

    if (!map || !function || map->size == 0) {
        return;
    }
    for (size_t i = 0; i < map->size; ++i) {
        gnMapNode* node = map->raw[i];
        while (node) {
            next = node->next;
            function(node->key, node->data, arg);
            node = next;
        }
    }
}
