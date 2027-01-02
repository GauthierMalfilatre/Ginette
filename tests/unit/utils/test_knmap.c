#include <criterion/criterion.h>
#include "gnet/utils/hashmap/hashmap.h"

Test(utils_hashmap, creation_and_destruction)
{
    gnMap * map = gnMap_create(gnMap_basicHash, 2);

    cr_assert_not_null(map, "Map should'nt be NULL. Got %p\n", map);

    gnMap_destroy(map);
}
