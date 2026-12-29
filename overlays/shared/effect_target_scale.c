#include "effect_targets.h"

/* F3 TU rank 41: target scale. */

void effect_target_get_scale(int idx, float *out)
{
    void *h = effect_target_get_handle(idx);
    float s = Ch_GetDataScale(h) * 0.001f;

    out[0] = Ch_GetScaleX(h) * s;
    out[1] = Ch_GetScaleY(h) * s;
    out[2] = Ch_GetScaleZ(h) * s;
}

void effect_target_set_scale(int idx, float *v)
{
    Ch_SetScale(effect_target_get_handle(idx), 7, v[0], v[1], v[2]);
}

void effect_targets_set_uniform_scale(float f)
{
    float v[3];
    int i;

    v[2] = f;
    v[1] = f;
    v[0] = f;
    for (i = 0; i < g_targets.count; i++) {
        effect_target_set_scale(i, v);
    }
}

float effect_target_get_height(int idx)
{
    void *h = effect_target_get_handle(idx);

    return Ch_GetFixHeight(h) * Ch_GetScaleY(h);
}
