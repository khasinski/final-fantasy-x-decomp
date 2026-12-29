#include "effect_camera.h"
#include "vu0.h"
#include "camera_track.h"


void effect_camera_track_set_lerp(EffectCamera *camera, s32 trackIndex, void *start, void *end, s32 frames)
{
    EffectTrack *track = effect_camera_get_track(camera, trackIndex);

    MMI_COPY_VEC_A3(&track->from, start);
    MMI_COPY_VEC_A3(&track->to, end);
    track->pos = 0;
    track->type = 1;
    track->to.w = 1.0f;
    track->from.w = 1.0f;
    track->step = 1.0f / (float)frames;
}

void effect_camera_track_set_vel(EffectCamera *camera, s32 trackIndex, void *velocity, void *acceleration, s32 frames)
{
    EffectTrack *track = effect_camera_get_track(camera, trackIndex);
    float z;

    MMI_COPY_VEC_A3(&track->from, velocity);
    MMI_COPY_VEC_A3(&track->to, acceleration);
    z = 0.0f;
    track->total = frames;
    track->to.w = z;
    track->from.w = z;
    track->type = 2;
}
