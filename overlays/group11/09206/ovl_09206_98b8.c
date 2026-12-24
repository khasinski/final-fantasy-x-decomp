#include "effect_camera.h"
#include "p8_types.h"

extern P8Task *g_camera_update_task;
extern int g_effect_camera_id;
extern s32 g_active_camera_index;
extern EffectCamera g_effect_cameras[3];
extern void *g_targets_mode;

int MsEffectCameraGet(s32 a, u32 b, s32 c);
int MsCameraResetMove(int camera, s32 idx);
void effect_pause_special_camera(void);
void effect_camera_stop_tracks(EffectCamera *s);
P8Task *effect_task_alloc(P8TaskFn fn);
void effect_task_enqueue(P8Task *n);
void effect_task_free(P8Task *n);
void effect_camera_update(EffectCamera *s);
void effect_camera_update_all_cb(P8Task *task);

void effect_camera_init(s32 a0)
{
    s32 i;
    EffectCamera *s;
    P8Task *node;

    g_effect_camera_id = MsEffectCameraGet(0, 0, 7);
    MsCameraResetMove(g_effect_camera_id, 0);
    MsCameraResetMove(g_effect_camera_id, 1);

    if (g_targets_mode == 0) {
        effect_pause_special_camera();
    }

    s = g_effect_cameras;
    for (i = 0; i < 3; i++, s++) {
        s->shakeMode = 0;
        s->unk145 = 0;
        s->useTransform = 0;
        s->active = 0;
        s->position.w = 1.0f;
        s->target.w = 1.0f;
        effect_camera_stop_tracks(s);
        s->unk40 = 0;
        s->unk44 = 0;
        s->roll = 0;
        s->position.x = 0;
        s->position.y = 0;
        s->position.z = 0;
        s->target.x = 0;
        s->target.y = 0;
        s->target.z = 0;
        s->screenDepth = 1024.0f;
    }

    g_active_camera_index = 0;
    if (a0 == 1) {
        node = effect_task_alloc(effect_camera_update_all_cb);
        node->group = a0;
        effect_task_enqueue(node);
    } else {
        node = 0;
    }
    g_camera_update_task = node;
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
