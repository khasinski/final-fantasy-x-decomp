#include "effect_camera.h"
#include "shared/battle/effect_types.h"
#include "shared/battle/effect_api.h"

extern P8Task *g_camera_update_task;
extern int g_effect_camera_id;
extern s32 g_active_camera_index;
extern EffectCamera g_effect_cameras[3];
extern void *g_targets_mode;

int MsEffectCameraGet(s32 a, u32 b, s32 c);
int MsCameraResetMove(int camera, s32 idx);
void effect_pause_special_camera(void);
void effect_camera_stop_tracks(EffectCamera *s);
void effect_camera_update(EffectCamera *s);
void effect_camera_update_all_cb(P8Task *task);

void effect_camera_init(s32 startUpdateTask)
{
    s32 i;
    EffectCamera *camera;
    P8Task *task;

    g_effect_camera_id = MsEffectCameraGet(0, 0, 7);
    MsCameraResetMove(g_effect_camera_id, 0);
    MsCameraResetMove(g_effect_camera_id, 1);

    if (g_targets_mode == 0) {
        effect_pause_special_camera();
    }

    camera = g_effect_cameras;
    for (i = 0; i < 3; i++, camera++) {
        camera->shakeMode = 0;
        camera->unk145 = 0;
        camera->useTransform = 0;
        camera->active = 0;
        camera->position.w = 1.0f;
        camera->target.w = 1.0f;
        effect_camera_stop_tracks(camera);
        camera->unk40 = 0;
        camera->unk44 = 0;
        camera->roll = 0;
        camera->position.x = 0;
        camera->position.y = 0;
        camera->position.z = 0;
        camera->target.x = 0;
        camera->target.y = 0;
        camera->target.z = 0;
        camera->screenDepth = 1024.0f;
    }

    g_active_camera_index = 0;
    if (startUpdateTask == 1) {
        task = effect_task_alloc(effect_camera_update_all_cb);
        task->group = startUpdateTask;
        effect_task_enqueue(task);
    } else {
        task = 0;
    }
    g_camera_update_task = task;
}

void effect_camera_free(void)
{
    if (g_camera_update_task != 0) {
        effect_task_free(g_camera_update_task);
        g_camera_update_task = 0;
    }
}

void effect_camera_update_all(void)
{
    s32 i;
    EffectCamera *s = g_effect_cameras;
    for (i = 0; i < 3; i++, s++) {
        effect_camera_update(s);
    }
}
