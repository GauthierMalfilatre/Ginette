/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Destroy an KRONKNET buffer
*/
#include "gnet/utils/rbuff/rbuff.h"
#include "stdlib.h"
#include "rbuff.h"

void gnRBuff_destroy(gnRBuff *buff)
{
    if (!buff) {
        return;
    }
    gnRBuff_clean(buff);
    free(buff);
}
