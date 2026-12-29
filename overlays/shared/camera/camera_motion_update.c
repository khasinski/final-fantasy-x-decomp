#include "effect_camera.h"
#include "shared/math/vector_ops.h"
#include "shared/draw/vu0_overlay.h"

void sceVu0InterVectorXYZ(float *dst, EffectVec *v1, EffectVec *v0, float t);

void effect_camera_track_step_lerp(EffectTrack *s, float *dst)
{
    s->pos += s->step;
    if (s->pos < 1.0f) {
        sceVu0InterVectorXYZ(dst, &s->to, &s->from, s->pos);
    } else {
        copy_vec(dst, &s->to);
        s->type = 0;
    }
}

void effect_camera_track_step_vel(EffectTrack *s, float *dst)
{
    OVL_ADD_XYZ_SPLIT_LOAD(&s->from, &s->from, &s->to);

    VU0_ADD_XYZ_INPLACE(dst, &s->from);

    if (--s->total <= 0) {
        s->type = 0;
    }
}
