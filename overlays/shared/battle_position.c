#include "effect_targets.h"

/* F3 TU rank 150. */

void effect_target_get_btl_pos(int idx, float *pos)
{
    MsGetChrBtlPos(effect_target_get_chr_id(idx), pos);
}
