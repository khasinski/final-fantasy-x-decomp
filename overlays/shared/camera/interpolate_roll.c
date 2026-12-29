#include "camera_math.h"

/* Scalar ramp steps (family F9, TU rank 74, file09206). */

#define PI 3.1415927f
#define TWO_PI 6.2831855f

float angle_table_sample_smooth(float x, float *tbl, int n, int stride);

void effect_camera_roll_step_lerp(EffectRamp *ramp, float *out)
{
    if (--ramp->left != 0) {
        float t = (float)ramp->left / (float)ramp->len;
        float v = ramp->a * (1.0f - t) + ramp->b * t;

        if (v > PI) {
            v -= TWO_PI;
        } else if (v < -PI) {
            v += TWO_PI;
        }
        *out = v;
    } else {
        *out = ramp->end;
        ramp->type = 0;
    }
}

void effect_camera_roll_step_table(EffectRamp *ramp, float *out)
{
    float *tbl = ramp->table;

    if (--ramp->left != 0) {
        ramp->a += ramp->b;
        *out = angle_table_sample_smooth(ramp->a, tbl, ramp->len, 1);
    } else {
        ramp->type = 0;
        tbl += ramp->len - 1;
        *out = *tbl;
    }
}
