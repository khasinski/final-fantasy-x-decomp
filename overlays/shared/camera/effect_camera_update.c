#include "effect_camera.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
extern int g_effect_camera_id;

void effect_camera_track_step(EffectTrack *track, EffectVec *out);
void effect_camera_roll_step(EffectRamp *ramp, float *out);
void effect_camera_depth_step(EffectRamp *ramp, float *out);
void effect_camera_shake_apply(EffectCamera *camera);
void MsCameraSetRect(int cam, s32 which, EffectVec *point);
void MsCameraSetRoll(int cam, float f0);

void effect_camera_update(EffectCamera *camera)
{
    EffectVec position;
    EffectVec target;

    effect_camera_track_step(&camera->track[1], &camera->target);
    effect_camera_track_step(&camera->track[0], &camera->position);
    effect_camera_roll_step(&camera->ramp[0], &camera->roll);
    effect_camera_depth_step(&camera->ramp[1], &camera->screenDepth);

    switch (camera->shakeMode) {
    case 0:
        break;
    case 1:
        effect_camera_shake_apply(camera);
        break;
    }

    if (camera->active == 1) {
        int cam;

        if (camera->useTransform == 0) {
            MMI_COPY_VEC_A3(&position, &camera->position);
            MMI_COPY_VEC_A3(&target, &camera->target);
        } else {
            sceVu0ApplyMatrix(&position, camera, &camera->position);
            sceVu0ApplyMatrix(&target, camera, &camera->target);
        }

        cam = g_effect_camera_id;
        MsCameraSetRect(cam, 1, &position);
        MsCameraSetRect(cam, 0, &target);
        MsCameraSetRoll(cam, camera->roll);
        MsCameraSetScrDpt(cam, camera->screenDepth);
    }
}
