#include "shared/camera/camera_math.h"
#include "shared/battle/effect_api.h"

/* Eased angle-triple track step (family F9, TU rank 89, file09206). */


void effect_camera_track_step_table_eased(EffectTrack *track, float out[3])
{
    float *src = track->src;

    if (--track->total != 0) {
        float *w;
        float x;

        track->pos += track->step;
        w = track->arg;
        x = curve_blend_5pt(w[0], w[1], w[2], w[3], w[4], track->pos);
        out[0] = float_table_sample_smooth(x, src, track->count, 3);
        out[1] = float_table_sample_smooth(x, src + 1, track->count, 3);
        out[2] = float_table_sample_smooth(x, src + 2, track->count, 3);
    } else {
        track->type = 0;
        src += track->count * 3 - 3;
        out[0] = src[0];
        out[1] = src[1];
        out[2] = src[2];
    }
}
