#include "effect_targets.h"

/* F3 TU rank 177. */

int effect_target_get_model_id(int idx)
{
    return MsGetChrModelID(effect_target_get_chr_id(idx));
}
