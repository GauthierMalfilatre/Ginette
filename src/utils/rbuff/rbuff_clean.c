/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Clean an KRONKNET buffer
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
