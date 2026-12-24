/* Overlay 09559: rank 268 track curve evaluator (0x01B03D08..0x01B03E40). */
#include "scene_camera.h"

float curve_blend_5pt(float, float, float, float, float, float);
float float_table_sample_smooth(float, float *, int, int);

void effect_camera_track_step_table_eased(CameraTrack *track, float *out) {
    CameraPoint *p = track->points;
    if (--track->remaining != 0) {
        float *q;
        float t;
        track->phase += track->step;
        q = track->curve;
        t = curve_blend_5pt(q[0], q[1], q[2], q[3], q[4], track->phase);
        if (t >= (float)track->count) {
            t = (float)track->count - 1e-6;
        }
        out[0] = float_table_sample_smooth(t, &p->x, track->count, 3);
        out[1] = float_table_sample_smooth(t, &p->y, track->count, 3);
        out[2] = float_table_sample_smooth(t, &p->z, track->count, 3);
    } else {
        track->mode = 0;
        p += track->count - 1;
        out[0] = p->x;
        out[1] = p->y;
        out[2] = p->z;
    }
}
