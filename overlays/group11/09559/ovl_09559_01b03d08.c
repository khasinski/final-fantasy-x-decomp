/* Overlay 09559: rank 268 track curve evaluator (0x01B03D08..0x01B03E40). */
#include "scene_camera.h"

float curve_blend_5pt(float, float, float, float, float, float);
float float_table_sample_smooth(float, float *, int, int);

void effect_camera_track_step_table_eased(CameraTrack *a0, float *a1) {
    CameraPoint *p = a0->points;
    if (--a0->remaining != 0) {
        float *q;
        float t;
        a0->phase += a0->step;
        q = a0->curve;
        t = curve_blend_5pt(q[0], q[1], q[2], q[3], q[4], a0->phase);
        if (t >= (float)a0->count) {
            t = (float)a0->count - 1e-6;
        }
        a1[0] = float_table_sample_smooth(t, &p->x, a0->count, 3);
        a1[1] = float_table_sample_smooth(t, &p->y, a0->count, 3);
        a1[2] = float_table_sample_smooth(t, &p->z, a0->count, 3);
    } else {
        a0->mode = 0;
        p += a0->count - 1;
        a1[0] = p->x;
        a1[1] = p->y;
        a1[2] = p->z;
    }
}
