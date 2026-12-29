#include "effect_targets.h"

/* F3 TU rank 61. */

void effect_target_get_bone_pos(int idx, int a1, struct Vec4 *a2, float *out)
{
    Ch_ElemGetPos(effect_target_get_handle(idx), a1, a2, (struct Vec4 *)out);
    out[3] = 1.0f;
}

void effect_target_get_opt_pos(int idx, int a1, float *out)
{
    Ch_OptposGet(effect_target_get_handle(idx), a1, out);
    out[3] = 1.0f;
}
