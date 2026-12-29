#include "effect_camera.h"
#include "shared/math/vector_ops.h"
#include "shared/draw/vu0_overlay.h"

void sceVu0InterVectorXYZ(float *dst, EffectVec *v1, EffectVec *v0, float t);

void effect_camera_track_step_lerp(EffectTrack *track, float *dst)
{
    track->pos += track->step;
    if (track->pos < 1.0f) {
        sceVu0InterVectorXYZ(dst, &track->to, &track->from, track->pos);
    } else {
        copy_vec(dst, &track->to);
        track->type = 0;
    }
}

void effect_camera_track_step_vel(EffectTrack *track, float *dst)
{
    OVL_ADD_XYZ_SPLIT_LOAD(&track->from, &track->from, &track->to);

    VU0_ADD_XYZ_INPLACE(dst, &track->from);

    if (--track->total <= 0) {
        track->type = 0;
    }
}
