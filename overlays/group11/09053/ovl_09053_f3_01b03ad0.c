#include "p7_overlay.h"

/* F3 TU rank 129: handle of a chr id. */

void *effect_chr_get_handle(int chr)
{
    if (D_01B005A0.mode == 0) {
        return MsGetChrHandle(chr);
    }
    return AtelGetCharHandleFromBindPC(chr);
}
