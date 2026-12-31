/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Get remaining space from the KRONKNET ring buffer
*/
#include "gnet/utils/rbuff/rbuff.h"
#include <stddef.h>
#include "rbuff.h"

size_t gnRBuff_remaining(
    const gnRBuff *buff
)
{
    if (!buff) {
        return 0;
    }
    return (buff->size - 1) - ((buff->writer - buff->reader) & buff->mask);
}
