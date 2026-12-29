/* Shared 09427-cluster float track step (124 B, 1 func). */

#include "effect_camera.h"

extern float float_table_sample_smooth(float t, float *keys, int count, int stride);

void effect_camera_depth_step_table(EffectRamp *ramp, float *out)
{
    float *keys = ramp->table;
    if (--ramp->left != 0) {
        ramp->a += ramp->b;
        *out = float_table_sample_smooth(ramp->a, keys, ramp->len, 1);
    } else {
        ramp->type = 0;
        keys += ramp->len - 1;
        *out = *keys;
    }
}
