#include "effect_camera.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
extern int g_effect_camera_id;

void effect_camera_track_step(EffectTrack *a0, EffectVec *a1);
void effect_camera_roll_step(EffectRamp *a0, float *a1);
void effect_camera_depth_step(EffectRamp *a0, float *a1);
void effect_camera_shake_apply(EffectCamera *a0);
void MsCameraSetRect(int cam, s32 a1, EffectVec *a2);
void MsCameraSetRoll(int cam, float f0);

void effect_camera_update(EffectCamera *a0)
{
    EffectVec v0;
    EffectVec v1;

    effect_camera_track_step(&a0->track[1], &a0->target);
    effect_camera_track_step(&a0->track[0], &a0->position);
    effect_camera_roll_step(&a0->ramp[0], &a0->roll);
    effect_camera_depth_step(&a0->ramp[1], &a0->screenDepth);

    switch (a0->shakeMode) {
    case 0:
        break;
    case 1:
        effect_camera_shake_apply(a0);
        break;
    }

    if (a0->active == 1) {
        int cam;

        if (a0->useTransform == 0) {
            MMI_COPY_VEC_A3(&v0, &a0->position);
            MMI_COPY_VEC_A3(&v1, &a0->target);
        } else {
            sceVu0ApplyMatrix(&v0, a0, &a0->position);
            sceVu0ApplyMatrix(&v1, a0, &a0->target);
        }

        cam = g_effect_camera_id;
        MsCameraSetRect(cam, 1, &v0);
        MsCameraSetRect(cam, 0, &v1);
        MsCameraSetRoll(cam, a0->roll);
        MsCameraSetScrDpt(cam, a0->screenDepth);
    }
}
