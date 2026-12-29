#include "shared/target/effect_targets.h"

/* F3 TU rank 129: handle of a chr id. */

struct Chr *effect_chr_get_handle(int chr)
{
    if (g_targets.mode == 0) {
        return MsGetChrHandle(chr);
    }
    return AtelGetCharHandleFromBindPC(chr);
}
