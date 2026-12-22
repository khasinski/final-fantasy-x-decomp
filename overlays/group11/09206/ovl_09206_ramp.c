#include "p9_overlay.h"

/* Scalar ramp steps (family F9, TU rank 74, file09206). */

#define PI 3.1415927f
#define TWO_PI 6.2831855f

float angle_table_sample_smooth(float *tbl, int n, int stride, float x);

void effect_camera_roll_step_lerp(EffectRamp *r, float *out)
{
    if (--r->left != 0) {
        float t = (float)r->left / (float)r->len;
        float v = r->a * (1.0f - t) + r->b * t;

        if (v > PI) {
            v -= TWO_PI;
        } else if (v < -PI) {
            v += TWO_PI;
        }
        *out = v;
    } else {
        *out = r->end;
        r->type = 0;
    }
}

void effect_camera_roll_step_table(EffectRamp *r, float *out)
{
    float *tbl = r->table;

    if (--r->left != 0) {
        r->a += r->b;
        *out = angle_table_sample_smooth(tbl, r->len, 1, r->a);
    } else {
        r->type = 0;
        tbl += r->len - 1;
        *out = *tbl;
    }
}
