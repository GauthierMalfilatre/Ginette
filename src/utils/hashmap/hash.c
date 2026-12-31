/*
** FREE PROJECT, 2026
** GNET
** File description:
** Thomas Wang hash algorithm: https://gist.github.com/badboy/6267743
*/
#include "gnet/macros/optimization.h"
#include <stdint.h>

GN_API
uint64_t gnMap_basicHash(
    uint64_t key
)
{
    key = (~key) + (key << 21); 
    key = key ^ (key >> 24);
    key = (key + (key << 3)) + (key << 8);
    key = key ^ (key >> 14);
    key = (key + (key << 2)) + (key << 4);
    key = key ^ (key >> 28);
    key = key + (key << 31);
    return key;
}
