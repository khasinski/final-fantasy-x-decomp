#include "common.h"
#include "vu0.h"
#include "shared/camera/effect_camera.h"

#include "shared/battle/resident_api.h"

extern s32 g_effect_camera_id;

extern void MsCameraSetRect(s32, s32, void *);
extern void MsCameraSetRoll(s32, float);
extern void effect_camera_track_step(EffectTrack *, EffectVec *);
extern void effect_camera_roll_step(EffectRamp *, float *);
extern void effect_camera_depth_step(EffectRamp *, float *);
extern void effect_camera_shake_apply(EffectCamera *);

void effect_camera_update_gated(EffectCamera *camera) {
    EffectVec position;
    EffectVec target;

    if (Sg_GetCurExecFrames() != 0) {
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
    }

    if (camera->active == 1) {
        s32 p;
        if (camera->useTransform == 0) {
            MMI_COPY_VEC_A3(&position, &camera->position);
            MMI_COPY_VEC_A3(&target, &camera->target);
        } else {
            sceVu0ApplyMatrix(&position, &camera->transform, &camera->position);
            sceVu0ApplyMatrix(&target, &camera->transform, &camera->target);
        }
        p = g_effect_camera_id;
        MsCameraSetRect(p, 1, &position);
        MsCameraSetRect(p, 0, &target);
        MsCameraSetRoll(p, camera->roll);
        MsCameraSetScrDpt(p, camera->screenDepth);
    }
}
