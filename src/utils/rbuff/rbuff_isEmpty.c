/*
** FREE PROJECT, 2026
** GNET
** File description:
** Init a GNET buffer
*/
#include "gnet/utils/rbuff/rbuff.h"
#include <stddef.h>
#include <stdint.h>
#include "rbuff.h"

gnBool gnRBuff_isEmpty(
    const gnRBuff *buff
)
{
    return gnRBuff_usage(buff) == 0;
}
