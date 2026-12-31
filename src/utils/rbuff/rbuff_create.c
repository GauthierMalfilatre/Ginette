/*
** FREE PROJECT, 2026
** GNET
** File description:
** Create a GNET buffer
*/
#include "rbuff.h"
#include "gnet/utils/rbuff/rbuff.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "errno.h"

gnRBuff *gnRBuff_create(
    size_t size
)
{
    gnRBuff *buff = calloc(1, sizeof(gnRBuff));

    if (!buff) {
        errno = ENOMEM;
        return NULL;
    }
    if (gnRBuff_init(buff, size) != 0) {
        free(buff);
        return NULL;
    }
    return buff;
}
