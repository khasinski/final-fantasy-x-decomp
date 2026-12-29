#include "shared/target/effect_targets.h"

/* F3 TU rank 70: effect_target_get_bone_mtx matrix scaled by 1000 / effect_target_get_data_scale (rows 0..2). */

void effect_target_get_bone_mtx_unscaled(int idx, int bone, float *m)
{
    float s;

    effect_target_get_bone_mtx(idx, bone, m);
    s = 1000.0f / effect_target_get_data_scale(idx);
    sceVu0ScaleVectorXYZ(m, m, s);
    sceVu0ScaleVectorXYZ(m + 4, m + 4, s);
    sceVu0ScaleVectorXYZ(m + 8, m + 8, s);
}
