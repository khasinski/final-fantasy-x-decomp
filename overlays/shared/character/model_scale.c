#include "shared/target/effect_targets.h"

/* F3 TU rank 56. */

float effect_target_get_data_scale(int idx)
{
    return Ch_GetDataScale(effect_target_get_handle(idx));
}

void effect_target_make_scale_mtx(int idx, float *m)
{
    float s;
    void *h;

    sceVu0UnitMatrix(m);
    s = effect_target_get_data_scale(idx) * 0.001f;
    m[10] = s;
    m[5] = s;
    m[0] = s;
    h = effect_target_get_handle(idx);
    m[0] *= Ch_GetScaleX(h);
    m[5] *= Ch_GetScaleY(h);
    m[10] *= Ch_GetScaleZ(h);
}
