/*
** FREE PROJECT, 2026
** GNET
** File description:
** Clean an GNET buffer
*/
#include "rbuff.h"
#include "gnet/utils/rbuff/rbuff.h"
#include "stdlib.h"

void gnRBuff_clean(
    gnRBuff *buff
)
{
    if (buff->raw_buffer) {
        free(buff->raw_buffer);
    }
}
