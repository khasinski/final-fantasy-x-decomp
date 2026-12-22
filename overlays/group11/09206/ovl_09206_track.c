#include "p9_overlay.h"

/* Eased angle-triple track step (family F9, TU rank 89, file09206). */

float curve_blend_5pt(float a, float b, float c, float d, float e, float t);
float float_table_sample_smooth(float x, float *tbl, int n, int stride);

void effect_camera_track_step_table_eased(EffectTrack *t, float out[3])
{
    float *src = t->src;

    if (--t->total != 0) {
        float *w;
        float x;

        t->pos += t->step;
        w = t->arg;
        x = curve_blend_5pt(w[0], w[1], w[2], w[3], w[4], t->pos);
        out[0] = float_table_sample_smooth(x, src, t->count, 3);
        out[1] = float_table_sample_smooth(x, src + 1, t->count, 3);
        out[2] = float_table_sample_smooth(x, src + 2, t->count, 3);
    } else {
        t->type = 0;
        src += t->count * 3 - 3;
        out[0] = src[0];
        out[1] = src[1];
        out[2] = src[2];
    }
}
