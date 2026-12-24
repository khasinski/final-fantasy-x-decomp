#include "effect_camera.h"
#include "vu0.h"

EffectTrack *effect_camera_get_track(EffectCamera *a0, s32 a1);

void effect_camera_track_set_lerp(EffectCamera *a0, s32 a1, void *a2, void *a3, s32 t0)
{
    EffectTrack *p = effect_camera_get_track(a0, a1);

    MMI_COPY_VEC_A3(&p->from, a2);
    MMI_COPY_VEC_A3(&p->to, a3);
    p->pos = 0;
    p->type = 1;
    p->to.w = 1.0f;
    p->from.w = 1.0f;
    p->step = 1.0f / (float)t0;
}

void effect_camera_track_set_vel(EffectCamera *a0, s32 a1, void *a2, void *a3, s32 t0)
{
    EffectTrack *p = effect_camera_get_track(a0, a1);
    float z;

    MMI_COPY_VEC_A3(&p->from, a2);
    MMI_COPY_VEC_A3(&p->to, a3);
    z = 0.0f;
    p->total = t0;
    p->to.w = z;
    p->from.w = z;
    p->type = 2;
}
