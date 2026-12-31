/*
** FREE PROJECT, 2026
** GNET
** File description:
** Destroy an GNET buffer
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
