#include "effect_targets.h"

/* F3 TU rank 61. */

void effect_target_get_bone_pos(int idx, int bone, struct Vec4 *offset, float *out)
{
    Ch_ElemGetPos(effect_target_get_handle(idx), bone, offset, (struct Vec4 *)out);
    out[3] = 1.0f;
}

void effect_target_get_opt_pos(int idx, int optIndex, float *out)
{
    Ch_OptposGet(effect_target_get_handle(idx), optIndex, out);
    out[3] = 1.0f;
}
