#include "shared/camera/camera_math.h"

/* Linear angle-triple track step (family F9, TU rank 69 third function; its two neighbours use
 * VU0 / lq-a3 inline asm and stay out). */

float float_table_sample_smooth(float x, float *tbl, int n, int stride);

void effect_camera_track_step_table(EffectTrack *track, float out[3])
{
    float *src = track->src;

    if (--track->total != 0) {
        track->pos += track->step;
        out[0] = float_table_sample_smooth(track->pos, src, track->count, 3);
        out[1] = float_table_sample_smooth(track->pos, src + 1, track->count, 3);
        out[2] = float_table_sample_smooth(track->pos, src + 2, track->count, 3);
    } else {
        track->type = 0;
        src += track->count * 3 - 3;
        out[0] = src[0];
        out[1] = src[1];
        out[2] = src[2];
    }
}
