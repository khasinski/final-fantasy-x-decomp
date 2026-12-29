#include "shared/target/effect_targets.h"

/* F3 TU rank 122. */

void effect_target_get_bone_mtx(int idx, int a1, void *a2)
{
    Ch_ElemGetMatrix(effect_target_get_handle(idx), a1, a2);
}
