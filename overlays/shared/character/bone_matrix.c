#include "shared/target/effect_targets.h"

/* F3 TU rank 122. */

void effect_target_get_bone_mtx(int idx, int bone, void *out)
{
    Ch_ElemGetMatrix(effect_target_get_handle(idx), bone, out);
}
